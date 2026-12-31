/* dialogs.h - Module header declarations for WGSCNF (dialogs.h). */
#ifndef DIALOGS_H
#define DIALOGS_H

#include <string>

void ShowAboutDialog(HWND hParent, const char *regName);
void ShowCantRunDialog(HWND hParent);
void ShowCantExitDialog(HWND hParent);
INT_PTR ShowExitDialog(HWND hParent);
BOOL ShowSearchDialog(HWND hParent, std::string &searchText);

HWND CreateSaveProgressDialog(HWND hParent);
void UpdateSaveProgressDialog(HWND hDlg, const char *fileName, int pct);
void DestroySaveProgressDialog(HWND hDlg);

HWND CreateReportProgressDialog(HWND hParent, const char *reportFile);
void UpdateReportProgressDialog(HWND hDlg, int pct);

void RunMsxDialog(HWND hParent, int argc, char **argv);

#endif
