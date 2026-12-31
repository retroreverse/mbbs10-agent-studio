/* galacth.h - Active HTML framework (GALACTH.DLL) imported class and helper declarations. */
#ifndef GALACTH_H
#define GALACTH_H

/* Preserve the class spellings recorded by Borland RTTI. */
#define WgUserID wgUserID
#define WgTvbDef wgsDefinition

class tvbDefinition {
public:
    char *name;         /* 04 */

    tvbDefinition(const char *nm);
    virtual ~tvbDefinition();
    virtual short claim(const char *nm);
    virtual const char *getValue(const char *nm) = 0;

    void registerDef();
};

class acthUserID {
public:
    acthUserID();
    virtual ~acthUserID();
    virtual const char *name() = 0;
    virtual int verify(const char *pwd) = 0;
    virtual int vslotC() = 0;
    virtual void vslot10() = 0;
    virtual int vslot14() = 0;

    static void setUIDfactory(acthUserID *(*fn)(const char *));
};

#endif
