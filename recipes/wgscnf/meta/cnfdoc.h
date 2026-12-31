/* cnfdoc.h - Module header declarations for WGSCNF (cnfdoc.h). */
#ifndef CNFDOC_H
#define CNFDOC_H

#include <map>
#include <string>
#include <vector>
#include "treedata.h"

struct CnfDocListener {
    void *ctx;
    void (*onItemAdded)(void *ctx, const std::string &key, TreeData &td, LONG bytesRead, LONG totalBytes);
    void (*onItemModified)(void *ctx, const std::string &key, BOOL modified);
    void (*onHingesUpdated)(void *ctx, const std::string &parentKey);
};

class CnfDoc {
public:
    CnfDoc();
    ~CnfDoc();

    void SetListener(const CnfDocListener *listener);
    void Clear();

    void AddOption(const char *curfn, option *ldrop, FILE *rdfp,
                   int optLevel, LONG levelHelpPtr, int levelHelpLen,
                   LONG bytesRead, LONG totalBytes);

    BOOL Lookup(const std::string &key, TreeData &outData) const;
    BOOL Set(const std::string &key, const TreeData &data);
    void SetItemModified(const std::string &key, BOOL modified);

    BOOL IsModified() const { return m_modCount > 0; }
    int ModCount() const { return m_modCount; }

    std::string FindFirst(const std::string &target);
    std::string FindNext();

    const std::vector<std::string> &Order() const { return m_order; }

private:
    std::map<std::string, TreeData> m_items;
    std::vector<std::string> m_order;
    std::string m_lastSearch;
    size_t m_searchIdx;
    int m_modCount;
    CnfDocListener m_listener;
};

#endif
