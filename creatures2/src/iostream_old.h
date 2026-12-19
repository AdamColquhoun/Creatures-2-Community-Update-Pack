// Creatures2.exe old iostream classes: the pre-standard C++ file streams of MSVC 4.2 (<fstream.h>, in MSVCIRT.dll).
// The game uses them in two places: the log window writes its text to a file with ofstream (src/log_dialog.cpp,
// "Log.txt"), and the creature skeleton code reads the body and limb joint files (".ATT") with ifstream
// (src/skeleton.cpp, LoadBodyJoints and LoadLimbJoints).
// Only the members the game imports are declared, the way the library declares them; nothing here is reconstructed
// code. ifstream / ofstream derive from istream / ostream, which share the virtual base ios. The opaque byte arrays
// stand in for library fields the game never touches, so that the object sizes match.
#pragma once

// the buffer behind a stream (filebuf is the file kind)
class streambuf {
public:
    virtual ~streambuf();  // ??1streambuf@@UAE@XZ
protected:
    char m_streambufData[0x48];  // +0x04 the buffer pointers and flags (not modelled)
};

// the shared base of every stream: its state and the buffer it reads or writes
class ios {
public:
    enum open_mode { in = 0x01, out = 0x02, ate = 0x04, app = 0x08, trunc = 0x10, nocreate = 0x20, noreplace = 0x40, binary = 0x80 };
    virtual ~ios();  // ??1ios@@UAE@XZ
    streambuf* rdbuf() const { return bp; }  // ios.h inline
protected:
    ios();
    streambuf* bp;  // +0x04
    char m_iosData[0x38];  // +0x08 state, flags, width, fill, the lock (not modelled): sizeof(ios) is 0x40, the extent
                           // MSVCIRT's ifstream constructor writes from the virtual base (LoadBodyJoints' local)
};

// a stream buffer over an open file handle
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

// (class 180) ofstream: an output file stream, the log window's file.
class ofstream : public ostream {
public:
    ofstream();                                                                  // ??0ofstream@@QAE@XZ
    ~ofstream();                                                                 // ??1ofstream@@UAE@XZ
    void open(const char* name, int mode = ios::out, int prot = filebuf::openprot);  // ?open@ofstream@@QAEXPBDHH@Z
    void close();                                                                // ?close@ofstream@@QAEXXZ
    filebuf* rdbuf() const { return (filebuf*)ostream::rdbuf(); }               // fstream.h inline
    int is_open() const { return rdbuf()->is_open(); }                          // fstream.h inline
};

// an input stream; the game only reads whole numbers with it
class istream : virtual public ios {
public:
    istream& operator>>(int& n);  // ??5istream@@QAEAAV0@AAH@Z
private:
    int _fGline;   // +0x04 (MSVC 4.2 <istream.h>; after the vbptr)
    int x_gcount;  // +0x08: the virtual base ios starts at +0x0c (LoadBodyJoints passes ~ifstream / ~ios this + 0x0c)
};

// an input file stream: the skeleton code's joint files
class ifstream : public istream {
public:
    ifstream(const char* name, int mode = ios::in, int prot = filebuf::openprot);  // ??0ifstream@@QAE@PBDHH@Z
    ~ifstream();                                                                    // ??1ifstream@@UAE@XZ
};
