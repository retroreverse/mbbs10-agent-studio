/* treedata.h - Module header declarations for WGSCNF (treedata.h). */
#ifndef TREEDATA_H
#define TREEDATA_H

#include <string>
#include <vector>
#include "option.h"

class TreeData {
public:
    TreeData();
    TreeData(const TreeData &oldTd);
    ~TreeData();
    TreeData &operator=(const TreeData &oldTd);
    BOOL Modified() const;

    int itemLevel;
    std::string filename;
    std::string header;
    HTREEITEM treePtr;
    std::string parentKey;
    option *opPtr;
    std::string helpText;
    std::string lineDesc;
    int modCount;

    std::vector<std::string> hingees;
    std::vector<std::string> langBlocks;

private:
    void DecReferences();
};

#endif
