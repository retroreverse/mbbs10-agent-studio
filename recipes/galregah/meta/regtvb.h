/* regtvb.h - Module header declarations for GALREGAH (regtvb.h). */
#ifndef REGTVB_H
#define REGTVB_H

#include "enctvb.h"
#include "galreg.h"
#include "galregah.h"

extern HMCVFILE regahmb;

void __export __regtvb();

extern tvbEncString tvbIsAuth;
extern tvbEncString tvbHasCompleted;
extern tvbHtmlEnc tvbHasCompletedText;
extern tvbEncString tvbRerrCode;
extern tvbHtmlEnc tvbRerrMessage;
extern tvbHtmlEnc tvbUserId;
extern tvbUrlEnc tvbUserIdUrl;
extern tvbEncString tvbQuestionNumber;
extern tvbEncString tvbLargestAns;
extern tvbEncString tvbCanDelete;
extern tvbHtmlEnc tvbCanDeleteText;
extern tvbEncString tvbMaxAns;
extern tvbEncString tvbRlstCount;
extern tvbEncString tvbRlstOrder;
extern tvbEncString tvbRlstMoreHigh;
extern tvbEncString tvbRlstMoreLow;
extern tvbUrlEnc tvbRlstUserHigh;
extern tvbUrlEnc tvbRlstUserLow;
extern tvbHtmlEnc tvbRegNew;
extern tvbHtmlEnc tvbRegNewText;

extern tvbEncString **tvbQuestions;
extern tvbEncString **tvbAnswers;
extern tvbEncString **tvbMaxAnsArr;
extern tvbEncString **tvbNoListArr;
extern tvbEncString **tvbTargetArr;

extern tvbLinkEnc *tvbQuestion;
extern tvbLinkEnc *tvbAnswer;
extern tvbLinkEnc *tvbSummaryQ;
extern tvbLinkEnc *tvbSummaryA;

extern char *anchorTemplate;

void setRegRecordTvbs(const struct regrec *rec);
void enableRegAnswerLinks(bool on);
void clearAllRegTvbs();
void setRegNewTvbs(bool isNew);
void setRegNoListTvbs(bool empty);
void setRegTargetTvbs(bool useFrames);
void initFieldTvbs();
void setRegQuestionTvb(int idx);
void setRegAnswerTvb(int idx);
void clearRegAnswerTvbs();
void allocFieldTvbs(int nfds);
void freeFieldTvbs();
void initRegTvbMsgs();
void freeRegTvbMsgs();
void setRegCompletedTvbs(const char *userid);
void setRegCanDeleteTvbs(bool canDel);
void setRegErrorTvbs(int code);

#endif /* REGTVB_H */
