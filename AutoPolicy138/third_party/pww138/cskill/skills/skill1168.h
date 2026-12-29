#ifndef __CPPGEN_GNET_SKILL1168
#define __CPPGEN_GNET_SKILL1168
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1168 : public Skill
{
public:
    enum { SKILL_ID = 1168 };
    Skill1168() : Skill(SKILL_ID) {}
};
#endif
class Skill1168Stub : public SkillStub
{
public:
#ifdef _SKILL_SERVER
#endif
    Skill1168Stub() : SkillStub(1168)
    {
        cls = 2;
        name = L"荼毒众生（效果专用）";
        nativename = "荼毒众生（效果专用）";
        icon = "";
        max_level = 10;
        type = 3;
        apcost = 0;
        arrowcost = 0;
        apgain = 0;
        attr = 0;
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
        range.type = 0;
        doenchant = 1;
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        effect = "蜘蛛蟹技能.sgc";
        pre_skills.push_back(std::pair<ID, int>(0, 1));
#ifdef _SKILL_SERVER
#endif
    }
    virtual ~Skill1168Stub() {}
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
#ifdef _SKILL_SERVER
    bool StateAttack(Skill *skill) const
    {
        PlayerWrapper *Victim;
        PlayerWrapper *v3;
        double v5;
        double T0;
        float d;
        T0 = (double)skill->GetT0();
        v5 = ((long double)skill->GetLevel() * 0.02 + 0.1) * T0;
        d = (long double)(40 * skill->GetLevel()) + v5 + 546.0;
        Victim = skill->GetVictim();
        Victim->SetValue(d);
        v3 = skill->GetVictim();
        v3->SetEarthhurt(1);
        return 1;
    }
#endif
#ifdef _SKILL_SERVER
    int GetAttackspeed(Skill *skill) const
    {
        return 2;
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
        return 50;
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
