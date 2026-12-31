/* bstring.h - Module header declarations for GALWEBV (bstring.h). */
#ifndef GALWEBV_BSTRING_H
#define GALWEBV_BSTRING_H

#include <string.h>
#include <functional>

class StringInitializer {
    static int count;
public:
    StringInitializer();
    ~StringInitializer();
};

static StringInitializer stringInit;

struct StringData {
  char*array;
  int capacity;
  int nchars;
  int references;
  StringData();
  StringData(const char*source);
  StringData(const StringData&other);
  StringData(char c, int count);
  ~StringData();
  void reserve(int size);
  void addReference();
  void removeReference();
  int referenceCount()const;
  void created();
  void destroyed();
  static int instances;
};



typedef StringData TStringRef;
const size_t NPOS=(size_t)-1;

class String {
public:
    String();
    String(const char *text);
    String(const String &other);
    String(char c, int count=1);
    String(const String&other, size_t orig, size_t n=NPOS);
    size_t length() const { return p->nchars; }
    int compare(const String&other) const { return strcmp(c_str(), other.c_str()); }
    void to_lower();
    ~String();

    String &operator+=(const String &other);
    String &operator+=(const char *text);
    void append(const char *text, int count);
    int find(char c, int ignoreCase=0) const;
    int rfind(char c, int ignoreCase=0) const;
    int find(const char *part, int ignoreCase=0) const;

    String &operator=(const String &other);
    const char *c_str() const { return p->array; }
    String &operator=(const char *text);
    String &operator+=(char c);
    char &operator[](int pos);
    const char &operator[](int pos) const;
    String substr(int pos, int count=-1) const;
    void insert(unsigned int pos, const char *text);
    void remove(int pos, int count=-1);
    int find_first_of(const char *chars, int pos=0) const;
    int find_first_not_of(const char *chars, int pos=0) const;
    static void init();
    static void cleanup();
    static int npos;

private:
    TStringRef *p;
    void reserve(int size);
    void acquire();
    void release();
};

bool operator==(const String&a, const String&b);
bool operator==(const String&a, const char*b);
bool operator!=(const String&a, const String&b);
bool operator!=(const String&a, const char*b);
String operator+(const String&a, const String&b);
String operator+(const String&a, const char*b);

inline bool operator<(const String&left, const String&right) {
    bool result=strcmp(left.c_str(),right.c_str())<0; return result;
}

struct lessStr : public std::binary_function<String,String,bool> {
    bool operator()(const String &left, const String &right) const { return ::operator<(left, right); }
};

#endif
