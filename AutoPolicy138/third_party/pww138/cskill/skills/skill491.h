#ifndef __CPPGEN_GNET_SKILL491
#define __CPPGEN_GNET_SKILL491
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill491 : public Skill
{
public:
    enum { SKILL_ID = 491 };
    Skill491() : Skill(SKILL_ID) {}
};
#endif
class Skill491Stub : public SkillStub
{
public:
#ifdef _SKILL_SERVER
#endif
    Skill491Stub() : SkillStub(491)
    {
        cls = 1;
        name = L"狂·土精通";
        nativename = "狂·土精通";
        icon = "土精通2.dds";
        max_level = 1;
        type = 5;
        apcost = 0;
        arrowcost = 0;
        apgain = 0;
        attr = 0;
        rank = 31;
        eventflag = 1;
        is_senior = 1;
        time_type = 0;
        showorder = 1227;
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
        pre_skills.push_back(std::pair<ID, int>(101, 10));
#ifdef _SKILL_SERVER
#endif
    }
    virtual ~Skill491Stub() {}
#ifdef _SKILL_SERVER
    float GetHitrate(Skill *skill) const
    {
        return 1.0;
    }
#endif
#ifdef _SKILL_SERVER
    bool TakeEffect(Skill *skill) const
    {
        PlayerWrapper *Player;
        PlayerWrapper *v3;
        Player = skill->GetPlayer();
        Player->SetIncearth(0.2);
        v3 = skill->GetPlayer();
        v3->SetInccrit(1);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 1500000, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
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
        static const int array[10] = { 9562, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 99, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 1500000, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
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
