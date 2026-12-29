#ifndef __CPPGEN_GNET_SKILL110
#define __CPPGEN_GNET_SKILL110
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill110 : public Skill
{
public:
    enum { SKILL_ID = 110 };
    Skill110() : Skill(SKILL_ID) {}
};
#endif
class Skill110Stub : public SkillStub
{
public:
#ifdef _SKILL_SERVER
#endif
    Skill110Stub() : SkillStub(110)
    {
        cls = 4;
        name = L"＊";
        nativename = "＊";
        icon = "飞天神斧.dds";
        max_level = 10;
        type = 1;
        apcost = 0;
        arrowcost = 0;
        cpgain = 0;
        apgain = 0;
        attr = 0;
        rank = 3;
        eventflag = 0;
        time_type = 0;
        showorder = 140;
        allow_land = 1;
        allow_air = 1;
        allow_water = 1;
        allow_ride = 0;
        auto_attack = 0;
        long_range = 0;
        restrict_corpse = 0;
        allow_forms = 1;
        range.type = 0;
        doenchant = 0;
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        restrict_weapons.push_back(9);
        effect = "飞天神斧.sgc";
        pre_skills.push_back(std::pair<ID, int>(109, 1));
#ifdef _SKILL_SERVER
#endif
    }
    virtual ~Skill110Stub() {}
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
        static const int array[10] = { 20000, 20000, 20000, 30000, 30000, 30000, 40000, 40000, 40000, 40000 };
        return array[skill->GetLevel() - 1];
    }
#ifdef _SKILL_SERVER
    int GetAttackspeed(Skill *skill) const
    {
        return 0;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 8000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 1500;
    }
    float GetPraydistance(Skill *skill) const
    {
        PlayerWrapper *Player;
        double v4;
        Player = skill->GetPlayer();
        v4 = Player->GetRange() + 4.0;
        return (long double)skill->GetLevel() * 0.3 + v4;
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 55, 55, 55, 60, 60, 60, 65, 65, 65, 65 };
        return array[skill->GetLevel() - 1];
    }
    float GetAttackdistance(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_SERVER
    float GetEffectdistance(Skill *skill) const
    {
        return 30.0;
    }
#endif
    float GetAngle(Skill *skill) const
    {
        return 1.0 - ((long double)skill->GetLevel() * 2.5 + 20.0) * 0.0111111;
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
        return (long double)(skill->GetLevel() + 25);
    }
    float GetRadius(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_CLIENT
        int GetIntroduction (Skill * skill, wchar_t * buffer, int length, wchar_t * format) const
        {
            return _snwprintf (buffer, length, format);
        }
#endif
};
}
#endif
