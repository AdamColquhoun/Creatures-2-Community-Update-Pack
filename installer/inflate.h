/* Clean-room, zero-CRT RFC 1951 raw DEFLATE decompressor and IEEE CRC32.
 * Heap-friendly (no large stack frames) and strictly bounds-checked for Win95/98/2000.
 */
#ifndef C2_INFLATE_H
#define C2_INFLATE_H

#include <stdint.h>

static uint32_t g_crc_table[256];
static int g_crc_ready = 0;

static void c2_crc32_init(void) {
    uint32_t i, j, c;
    if (g_crc_ready) return;
    for (i = 0; i < 256; i++) {
        c = i;
        for (j = 0; j < 8; j++) {
            c = (c & 1u) ? (0xEDB88320u ^ (c >> 1)) : (c >> 1);
        }
        g_crc_table[i] = c;
    }
    g_crc_ready = 1;
}

static uint32_t c2_crc32(const uint8_t* data, uint32_t len) {
    uint32_t c = 0xFFFFFFFFu;
    uint32_t i;
    if (!g_crc_ready) c2_crc32_init();
    for (i = 0; i < len; i++) {
        c = g_crc_table[(c ^ data[i]) & 0xFFu] ^ (c >> 8);
    }
    return c ^ 0xFFFFFFFFu;
}

/* Huffman table for RFC 1951 (max 15-bit codes, max 288 symbols) */
typedef struct InfHuff {
    uint16_t count[16];
    uint16_t symbol[288];
} InfHuff;

typedef struct InfState {
    const uint8_t* src;
    uint32_t src_len;
    uint32_t src_pos;
    uint32_t bit_buf;
    int      bit_cnt;

    uint8_t* dst;
    uint32_t dst_cap;
    uint32_t dst_pos;

    InfHuff  litlen;
    InfHuff  dist;
    InfHuff  clen;
    uint8_t  lengths[288 + 32];
} InfState;

static int inf_need_bits(InfState* s, int n) {
    while (s->bit_cnt < n) {
        if (s->src_pos >= s->src_len) return 0;
        s->bit_buf |= ((uint32_t)s->src[s->src_pos++]) << s->bit_cnt;
        s->bit_cnt += 8;
    }
    return 1;
}

static int inf_bits(InfState* s, int n, uint32_t* out) {
    if (n == 0) { *out = 0; return 1; }
    if (!inf_need_bits(s, n)) return 0;
    *out = s->bit_buf & ((1u << n) - 1u);
    s->bit_buf >>= n;
    s->bit_cnt -= n;
    return 1;
}

static int inf_build_huff(InfHuff* h, const uint8_t* lengths, int num_syms) {
    uint16_t offs[16];
    int i, left;

    for (i = 0; i <= 15; i++) h->count[i] = 0;
    for (i = 0; i < num_syms; i++) {
        if (lengths[i] > 15) return 0;
        h->count[lengths[i]]++;
    }
    if (h->count[0] == num_syms) return 1;

    left = 1;
    for (i = 1; i <= 15; i++) {
        left <<= 1;
        left -= h->count[i];
        if (left < 0) return 0;
    }

    offs[1] = 0;
    for (i = 1; i < 15; i++) {
        offs[i + 1] = (uint16_t)(offs[i] + h->count[i]);
    }
    for (i = 0; i < num_syms; i++) {
        if (lengths[i] != 0) {
            h->symbol[offs[lengths[i]]++] = (uint16_t)i;
        }
    }
    return 1;
}

static int inf_decode(InfState* s, const InfHuff* h, int* out_sym) {
    int code = 0;
    int first = 0;
    int index = 0;
    int len;
    uint32_t b;

    for (len = 1; len <= 15; len++) {
        if (!inf_bits(s, 1, &b)) return 0;
        code |= (int)b;
        int cnt = h->count[len];
        if (code - cnt < first) {
            *out_sym = h->symbol[index + (code - first)];
            return 1;
        }
        index += cnt;
        first += cnt;
        first <<= 1;
        code <<= 1;
    }
    return 0;
}

static int inf_codes(InfState* s) {
    static const uint16_t len_base[29] = {
        3,4,5,6,7,8,9,10,11,13,15,17,19,23,27,31,
        35,43,51,59,67,83,99,115,131,163,195,227,258
    };
    static const uint8_t len_extra[29] = {
        0,0,0,0,0,0,0,0,1,1,1,1,2,2,2,2,
        3,3,3,3,4,4,4,4,5,5,5,5,0
    };
    static const uint16_t dist_base[30] = {
        1,2,3,4,5,7,9,13,17,25,33,49,65,97,129,193,
        257,385,513,769,1025,1537,2049,3073,4097,6145,8193,12289,16385,24577
    };
    static const uint8_t dist_extra[30] = {
        0,0,0,0,1,1,2,2,3,3,4,4,5,5,6,6,
        7,7,8,8,9,9,10,10,11,11,12,12,13,13
    };

    for (;;) {
        int sym = 0;
        if (!inf_decode(s, &s->litlen, &sym)) return 0;
        if (sym < 256) {
            if (s->dst_pos >= s->dst_cap) return 0;
            s->dst[s->dst_pos++] = (uint8_t)sym;
        } else if (sym == 256) {
            return 1;
        } else {
            uint32_t extra = 0;
            uint32_t length, distance, i;
            int dsym = 0;

            sym -= 257;
            if (sym >= 29) return 0;
            if (!inf_bits(s, len_extra[sym], &extra)) return 0;
            length = len_base[sym] + extra;

            if (!inf_decode(s, &s->dist, &dsym)) return 0;
            if (dsym >= 30) return 0;
            if (!inf_bits(s, dist_extra[dsym], &extra)) return 0;
            distance = dist_base[dsym] + extra;

            if (distance == 0 || distance > s->dst_pos) return 0;
            if (s->dst_pos + length > s->dst_cap) return 0;
            for (i = 0; i < length; i++) {
                s->dst[s->dst_pos] = s->dst[s->dst_pos - distance];
                s->dst_pos++;
            }
        }
    }
}

static int inf_fixed(InfState* s) {
    int i;
    for (i = 0; i < 144; i++) s->lengths[i] = 8;
    for (; i < 256; i++)      s->lengths[i] = 9;
    for (; i < 280; i++)      s->lengths[i] = 7;
    for (; i < 288; i++)      s->lengths[i] = 8;
    if (!inf_build_huff(&s->litlen, s->lengths, 288)) return 0;

    for (i = 0; i < 30; i++) s->lengths[i] = 5;
    if (!inf_build_huff(&s->dist, s->lengths, 30)) return 0;

    return inf_codes(s);
}

static int inf_dynamic(InfState* s) {
    static const uint8_t order[19] = {
        16,17,18,0,8,7,9,6,10,5,11,4,12,3,13,2,14,1,15
    };
    uint32_t nlen, ndist, ncode, v;
    uint8_t clen_lens[19];
    int i, total;

    if (!inf_bits(s, 5, &nlen)) return 0;
    if (!inf_bits(s, 5, &ndist)) return 0;
    if (!inf_bits(s, 4, &ncode)) return 0;
    nlen += 257;
    ndist += 1;
    ncode += 4;
    if (nlen > 286 || ndist > 30) return 0;

    for (i = 0; i < 19; i++) clen_lens[i] = 0;
    for (i = 0; i < (int)ncode; i++) {
        if (!inf_bits(s, 3, &v)) return 0;
        clen_lens[order[i]] = (uint8_t)v;
    }
    if (!inf_build_huff(&s->clen, clen_lens, 19)) return 0;

    total = (int)(nlen + ndist);
    i = 0;
    while (i < total) {
        int sym = 0;
        uint32_t rep = 0;
        uint8_t val = 0;
        if (!inf_decode(s, &s->clen, &sym)) return 0;
        if (sym < 16) {
            s->lengths[i++] = (uint8_t)sym;
        } else {
            if (sym == 16) {
                if (i == 0) return 0;
                val = s->lengths[i - 1];
                if (!inf_bits(s, 2, &rep)) return 0;
                rep += 3;
            } else if (sym == 17) {
                val = 0;
                if (!inf_bits(s, 3, &rep)) return 0;
                rep += 3;
            } else if (sym == 18) {
                val = 0;
                if (!inf_bits(s, 7, &rep)) return 0;
                rep += 11;
            } else {
                return 0;
            }
            if (i + (int)rep > total) return 0;
            while (rep--) s->lengths[i++] = val;
        }
    }
    if (s->lengths[256] == 0) return 0;
    if (!inf_build_huff(&s->litlen, s->lengths, (int)nlen)) return 0;
    if (!inf_build_huff(&s->dist, s->lengths + nlen, (int)ndist)) return 0;
    return inf_codes(s);
}

static int inf_stored(InfState* s) {
    uint16_t len, nlen;
    /* Discard remaining bits to byte boundary */
    s->bit_buf = 0;
    s->bit_cnt = 0;
    if (s->src_pos + 4 > s->src_len) return 0;
    len  = (uint16_t)(s->src[s->src_pos] | ((uint16_t)s->src[s->src_pos + 1] << 8));
    nlen = (uint16_t)(s->src[s->src_pos + 2] | ((uint16_t)s->src[s->src_pos + 3] << 8));
    s->src_pos += 4;
    if ((uint16_t)(len ^ 0xFFFFu) != nlen) return 0;
    if (s->src_pos + len > s->src_len) return 0;
    if (s->dst_pos + len > s->dst_cap) return 0;
    while (len--) {
        s->dst[s->dst_pos++] = s->src[s->src_pos++];
    }
    return 1;
}

/* Decompress raw RFC 1951 stream. Caller supplies a heap-allocated InfState scratch buffer. */
static int c2_inflate_raw(InfState* s,
                          const uint8_t* src, uint32_t src_len,
                          uint8_t* dst, uint32_t dst_cap,
                          uint32_t* out_len) {
    uint32_t bfinal = 0, btype = 0;
    s->src = src;
    s->src_len = src_len;
    s->src_pos = 0;
    s->bit_buf = 0;
    s->bit_cnt = 0;
    s->dst = dst;
    s->dst_cap = dst_cap;
    s->dst_pos = 0;

    do {
        if (!inf_bits(s, 1, &bfinal)) return 0;
        if (!inf_bits(s, 2, &btype)) return 0;
        if (btype == 0) {
            if (!inf_stored(s)) return 0;
        } else if (btype == 1) {
            if (!inf_fixed(s)) return 0;
        } else if (btype == 2) {
            if (!inf_dynamic(s)) return 0;
        } else {
            return 0;
        }
    } while (!bfinal);

    if (out_len) *out_len = s->dst_pos;
    return 1;
}

#endif /* C2_INFLATE_H */
