/* optcontrols.h - Module header declarations for WGSCNF (optcontrols.h). */
#ifndef OPTCONTROLS_H
#define OPTCONTROLS_H

#include <string>
#include <vector>
#include "option.h"
#include "treedata.h"

std::string ExpandNewLines(const std::string &st);
std::string CompressNewLines(const std::string &st);

BOOL ValidateOptionValue(char editType,
                         LONG floorVal,
                         LONG ceilingVal,
                         const std::string &rawVal,
                         std::string &outNormalized,
                         std::string &outReason);

struct ControlChangeCallback {
    void *ctx;
    void (*onModifiedChanged)(void *ctx, const std::string &key, BOOL modified);
    void (*onLanguageAdded)(void *ctx, const std::string &filename, int langIdx);
};

class StringEdit {
public:
    StringEdit();
    ~StringEdit();

    BOOL Create(DWORD dwStyle, const RECT &rect, HWND hParent, UINT nID, TreeData *ourData);
    void Destroy();

    void SetKey(const std::string &key) { m_key = key; }
    void SetCallbacks(const ControlChangeCallback &cb) { m_cb = cb; }
    void SetLimits(char editType, LONG floorVal, LONG ceilingVal) {
        m_editType = editType;
        m_floor = floorVal;
        m_ceiling = ceilingVal;
    }
    void SetFontHandle(HFONT hFont);

    void SetText(const char *newText);
    void ChangeText(const char *newText);
    std::string GetText() const;
    void SelectLanguage(int nLang);
    void Commit();
    BOOL IsValid(std::string *outReason = NULL);
    void Undo();
    BOOL AnyChangesFromOriginal() const;

    HWND hwnd() const { return m_hWnd; }
    void HandleEnChange();

private:
    void SetOpText(const std::string &newText, int nLang = 0);

    HWND m_hWnd;
    BOOL m_multiLine;
    option *m_opt;
    int m_curLang;
    char m_editType;
    LONG m_floor;
    LONG m_ceiling;
    BOOL m_modified;
    BOOL m_languageChecked;
    std::string m_key;
    std::string m_oldVal;
    std::string m_undoVal;
    std::vector<std::string> m_blockStrings;
    ControlChangeCallback m_cb;
};

class YesNoControl {
public:
    YesNoControl();
    ~YesNoControl();

    BOOL Create(const RECT &rect, HWND hParent, UINT idYes, UINT idNo, TreeData *ourData, HFONT hFont);
    void Destroy();
    void SetKey(const std::string &key) { m_key = key; }
    void SetCallbacks(const ControlChangeCallback &cb) { m_cb = cb; }
    void HandleCommand(UINT ctrlId);
    void SetValue(BOOL isYes);
    BOOL GetValue() const;

    HWND yesHwnd() const { return m_hYes; }
    HWND noHwnd() const { return m_hNo; }

private:
    HWND m_hYes;
    HWND m_hNo;
    option *m_opt;
    std::string m_key;
    ControlChangeCallback m_cb;
};

class EnumCombo {
public:
    EnumCombo();
    ~EnumCombo();

    BOOL Create(const RECT &rect, HWND hParent, UINT nID, TreeData *ourData, HFONT hFont);
    void Destroy();
    void SetKey(const std::string &key) { m_key = key; }
    void SetCallbacks(const ControlChangeCallback &cb) { m_cb = cb; }
    void HandleSelChange();

    HWND hwnd() const { return m_hWnd; }

private:
    HWND m_hWnd;
    option *m_opt;
    std::string m_key;
    ControlChangeCallback m_cb;
};

class LangCombo {
public:
    LangCombo();
    ~LangCombo();

    BOOL Create(const RECT &rect, HWND hParent, UINT nID, StringEdit *pEdit, HFONT hFont);
    void Destroy();
    void HandleSelChange();

    HWND hwnd() const { return m_hWnd; }

private:
    HWND m_hWnd;
    StringEdit *m_edit;
};

#endif
