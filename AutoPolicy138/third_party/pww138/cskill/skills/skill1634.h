#ifndef __CPPGEN_GNET_SKILL1634
#define __CPPGEN_GNET_SKILL1634
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1634 : public Skill
{
public:
    enum { SKILL_ID = 1634 };
    Skill1634() : Skill(SKILL_ID) {}
};
#endif
class Skill1634Stub : public SkillStub
{
public:
    Skill1634Stub() : SkillStub(1634)
    {
        cls = 127;
        name = L"闪电光环（效果专用） ";
        nativename = "闪电光环（效果专用） ";
        icon = "";
        max_level = 10;
        type = 3;
        apcost = 20;
        arrowcost = 0;
        apgain = 0;
        cpgain = 0;
        attr = 2;
        rank = 0;
        eventflag = 0;
        time_type = 0;
        showorder = 0;
        allow_land = 1;
        allow_air = 1;
        allow_water = 1;
        allow_ride = 0;
        auto_attack = 0;
        long_range = 1;
        restrict_corpse = 0;
        allow_forms = 0;
        range.type = 2;
        doenchant = 1;
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        effect = "武侠_狂风.sgc";
        pre_skills.push_back(std::pair<ID, int>(0, 1));
    }
    virtual ~Skill1634Stub() {}
#ifdef _SKILL_SERVER
    float GetHitrate(Skill *skill) const
    {
        return (long double)skill->GetLevel() * 0.05 + 1.2;
    }
#endif
#ifdef _SKILL_SERVER
    bool TakeEffect(Skill *skill) const
    {
        return 1;
    }
#endif
#ifdef _SKILL_SERVER
    bool StateAttack(Skill *skill) const
    {
        PlayerWrapper *Victim;
        PlayerWrapper *v3;
        PlayerWrapper *v4;
        PlayerWrapper *v5;
        float v7;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        v3 = skill->GetVictim();
        v3->SetAmount(0.0);
        v7 = (float)(1000 * skill->GetLevel());
        v4 = skill->GetVictim();
        v4->SetValue(v7);
        v5 = skill->GetVictim();
        v5->SetMagichurt(1);
        return 1;
    }
#endif
#ifdef _SKILL_SERVER
    int GetAttackspeed(Skill *skill) const
    {
        return 0;
    }
#endif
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
        return 5.0;
    }
};
}
#endif
