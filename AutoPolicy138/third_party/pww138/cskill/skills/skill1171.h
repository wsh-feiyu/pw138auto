#ifndef __CPPGEN_GNET_SKILL1171
#define __CPPGEN_GNET_SKILL1171
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1171 : public Skill
{
public:
    enum { SKILL_ID = 1171 };
    Skill1171() : Skill(SKILL_ID) {}
};
#endif
class Skill1171Stub : public SkillStub
{
public:
    Skill1171Stub() : SkillStub(1171)
    {
        cls = 255;
        name = L"王者";
        nativename = "王者";
        icon = "";
        max_level = 10;
        type = 6;
        apcost = 0;
        arrowcost = 0;
        apgain = 0;
        cpgain = 0;
        attr = 1;
        rank = 0;
        eventflag = 0;
        time_type = 0;
        showorder = 0;
        allow_land = 1;
        allow_air = 1;
        allow_water = 1;
        allow_ride = 0;
        auto_attack = 0;
        long_range = 0;
        restrict_corpse = 0;
        allow_forms = 0;
        range.type = 5;
        doenchant = 1;
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        effect = "九幽凶灵技能击中.sgc";
        pre_skills.push_back(std::pair<ID, int>(0, 1));
    }
    virtual ~Skill1171Stub() {}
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
        PlayerWrapper *v4;
        PlayerWrapper *v5;
        float d;
        d = (long double)skill->GetLevel() + 4.0;
        Victim = skill->GetVictim();
        Victim->SetProbability(d);
        v3 = skill->GetVictim();
        v3->SetTime(18000.0);
        v4 = skill->GetVictim();
        v4->SetRatio(100.0);
        v5 = skill->GetVictim();
        v5->SetIncpenetration(1);
        return 1;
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
        return 0.0;
    }
};
}
#endif
