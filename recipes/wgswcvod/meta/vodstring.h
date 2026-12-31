/* vodstring.h - Module header declarations for WGSWCVOD (vodstring.h). */
#ifndef VODSTRING_H
#define VODSTRING_H

#include <string.h>
#include <functional>

class StringModRefs {
    static int count;
public:
    StringModRefs();
    ~StringModRefs();
};

typedef StringModRefs StringInitializer;
static StringInitializer stringInit;

struct StringData {
  char*text;
  int capacity;
  int length;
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



class String {
public:
    String();
    String(const char *text);
    String(const String &other);
    String(char c, int count);
    ~String();

    String &operator+=(const String &other);
    String &operator+=(const char *text);
    void append(const char *text, int count);
    int find(char c, int ignoreCase=0) const;
    int rfind(char c, int ignoreCase=0) const;
    int find(const char *part, int ignoreCase=0) const;

    String &operator=(const String &other);
    int length() const { return buffer->length; }
    const char *c_str() const { return buffer->text; }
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
    StringData *buffer;
    void reserve(int size);
    void acquire();
    void release();
};

inline bool operator<(const String&left, const String&right) {
    bool result=strcmp(left.c_str(),right.c_str())<0; return result;
}

struct lessStr : public std::binary_function<String,String,bool> {
    bool operator()(const String &left, const String &right) const { return left<right; }
};

#endif
