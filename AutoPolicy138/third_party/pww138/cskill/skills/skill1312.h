#ifndef __CPPGEN_GNET_SKILL1312
#define __CPPGEN_GNET_SKILL1312
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1312 : public Skill
{
public:
    enum { SKILL_ID = 1312 };
    Skill1312() : Skill(SKILL_ID) {}
};
#endif
class Skill1312Stub : public SkillStub
{
public:
    Skill1312Stub() : SkillStub(1312)
    {
        cls = 255;
        name = L"时装精通";
        nativename = "时装精通";
        icon = "时装精通.dds";
        max_level = 10;
        type = 7;
        apcost = 0;
        arrowcost = 0;
        apgain = 0;
        cpgain = 0;
        attr = 0;
        rank = 0;
        eventflag = 0;
        time_type = 0;
        showorder = 3006;
        allow_land = 1;
        allow_air = 1;
        allow_water = 1;
        allow_ride = 0;
        auto_attack = 0;
        long_range = 0;
        restrict_corpse = 0;
        allow_forms = 0;
        range.type = 0;
        doenchant = 0;
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        effect = "";
        pre_skills.push_back(std::pair<ID, int>(0, 1));
    }
    virtual ~Skill1312Stub() {}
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
    int GetMaxAbility(Skill *skill) const
    {
        static const int array[10] = { 5, 10, 15, 20, 25, 30, 35, 40, 45, 50 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 100, 2300, 12000, 44000, 150000, 340000, 370000, 400000, 1250000, 4240000 };
        return array[skill->GetLevel() - 1];
    }
    int GetCoolingtime(Skill *skill) const
    {
        return 0;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 0;
    }
    float GetPraydistance(Skill *skill) const
    {
        return 0.0;
    }
    int GetRequiredItem(Skill *skill) const
    {
        static const int array[10] = { 23601, 23602, 23603, 23604, 23605, 23606, 23608, 23609, 23610, 23611 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 5, 20, 40, 60, 80, 100, 110, 120, 130, 140 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 100, 2800, 16000, 60000, 200000, 460000, 510000, 550000, 1700000, 5800000 };
        return array[skill->GetLevel() - 1];
    }
    float GetAttackdistance(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_SERVER
    float GetEffectdistance(Skill *skill) const
    {
        return 0.0;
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
        return 0.0;
    }
    float GetRadius(Skill *skill) const
    {
        return 0.0;
    }
};
}
#endif
