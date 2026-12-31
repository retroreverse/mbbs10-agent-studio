/* report.h - Module header declarations for WGSCNF (report.h). */
#ifndef REPORT_H
#define REPORT_H

#include <string>
#include "cnfdoc.h"

class Report {
public:
    Report();
    ~Report();

    void SetDoc(CnfDoc *doc) { m_doc = doc; }
    BOOL ReportToFile(const char *filename = NULL);
    BOOL PrintToPrinter(HWND hParent);

private:
    CnfDoc *m_doc;
    std::string m_reportDate;
    void SetupDate();
};

#endif
