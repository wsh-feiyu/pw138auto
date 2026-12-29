#ifndef __CPPGEN_GNET_SKILL14
#define __CPPGEN_GNET_SKILL14
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill14 : public Skill
{
public:
    enum { SKILL_ID = 14 };
    Skill14() : Skill(SKILL_ID) {}
};
#endif
class Skill14Stub : public SkillStub
{
public:
#ifdef _SKILL_SERVER
#endif
    Skill14Stub() : SkillStub(14)
    {
        cls = 4;
        name = L"＊";
        nativename = "＊";
        icon = "噬血.dds";
        max_level = 3;
        type = 3;
        apcost = 0;
        arrowcost = 0;
        cpgain = 0;
        apgain = 0;
        attr = 0;
        rank = 0;
        eventflag = 0;
        time_type = 0;
        showorder = 143;
        allow_land = 1;
        allow_air = 1;
        allow_water = 1;
        allow_ride = 0;
        auto_attack = 0;
        long_range = 0;
        restrict_corpse = 1;
        allow_forms = 1;
        range.type = 0;
        doenchant = 0;
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        restrict_weapons.push_back(9);
        effect = "噬血.sgc";
        pre_skills.push_back(std::pair<ID, int>(0, 1));
#ifdef _SKILL_SERVER
#endif
    }
    virtual ~Skill14Stub() {}
#ifdef _SKILL_SERVER
    float GetHitrate(Skill *skill) const
    {
        return 1.0;
    }
#endif
#ifdef _SKILL_SERVER
    bool TakeEffect(Skill *skill) const
    {
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 1500, 2000, 2500, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
    int GetCoolingtime(Skill *skill) const
    {
        return 20000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 3000;
    }
    float GetPraydistance(Skill *skill) const
    {
        return 4.0;
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 5, 15, 25, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
    float GetAttackdistance(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_SERVER
    float GetEffectdistance(Skill *skill) const
    {
        return 5.0;
    }
#endif
    float GetAngle(Skill *skill) const
    {
        return 1.0;
    }
    float GetCpcost(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_SERVER
    int GetEnmity(Skill *skill) const
    {
        return 0;
    }
#endif
    float GetGpcost(Skill *skill) const
    {
        return 0.0;
    }
    float GetMpcost(Skill *skill) const
    {
        return (long double)(5 * skill->GetLevel() + 10);
    }
    float GetRadius(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_CLIENT
        int GetIntroduction (Skill * skill, wchar_t * buffer, int length, wchar_t * format) const
        {
            return _snwprintf (buffer, length, format, skill->GetLevel ());

        }
#endif
};
}
#endif
