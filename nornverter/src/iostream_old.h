// NornVerter.exe's copy of the old iostream declarations (MSVCIRT.dll, MSVC 4.2's <fstream.h>): the members Creatures2.exe imports, declared as the
// library declares them (imports, not reconstructed). ifstream / ofstream derive from istream / ostream, which share the
// virtual base ios.
#pragma once

class streambuf {
public:
    virtual ~streambuf();  // ??1streambuf@@UAE@XZ
protected:
    char m_streambufData[0x48];  // +0x04 the buffer pointers and flags (not modelled)
};

class ios {
public:
    enum open_mode { in = 0x01, out = 0x02, ate = 0x04, app = 0x08, trunc = 0x10, nocreate = 0x20, noreplace = 0x40, binary = 0x80 };
    virtual ~ios();  // ??1ios@@UAE@XZ
    streambuf* rdbuf() const { return bp; }  // ios.h inline
protected:
    ios();
    streambuf* bp;  // +0x04
};

class filebuf : public streambuf {
public:
    static const int openprot;  // ?openprot@filebuf@@2HB
    static const int sh_read;   // ?sh_read@filebuf@@2HB
    int fd() const { return x_fd; }                  // fstream.h inline
    int is_open() const { return x_fd != -1; }       // fstream.h inline
    int x_fd;  // +0x4c the file handle (-1: closed)
};

class ostream : virtual public ios {
};

// (class 180) ofstream: the log window's file.
class ofstream : public ostream {
public:
    ofstream();                                                                  // ??0ofstream@@QAE@XZ
    ~ofstream();                                                                 // ??1ofstream@@UAE@XZ
    void open(const char* name, int mode = ios::out, int prot = filebuf::openprot);  // ?open@ofstream@@QAEXPBDHH@Z
    void close();                                                                // ?close@ofstream@@QAEXXZ
    filebuf* rdbuf() const { return (filebuf*)ostream::rdbuf(); }               // fstream.h inline
    int is_open() const { return rdbuf()->is_open(); }                          // fstream.h inline
};

class istream : virtual public ios {
public:
    istream& operator>>(int& n);  // ??5istream@@QAEAAV0@AAH@Z
};

class ifstream : public istream {
public:
    ifstream(const char* name, int mode = ios::in, int prot = filebuf::openprot);  // ??0ifstream@@QAE@PBDHH@Z
    ~ifstream();                                                                    // ??1ifstream@@UAE@XZ
};
