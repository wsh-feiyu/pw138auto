#ifndef __CPPGEN_GNET_SKILL1179
#define __CPPGEN_GNET_SKILL1179
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1179 : public Skill
{
public:
    enum { SKILL_ID = 1179 };
    Skill1179() : Skill(SKILL_ID) {}
};
#endif
class Skill1179Stub : public SkillStub
{
public:
    Skill1179Stub() : SkillStub(1179)
    {
        cls = 255;
        name = L"急速";
        nativename = "急速";
        icon = "";
        max_level = 10;
        type = 6;
        apcost = 0;
        arrowcost = 0;
        apgain = 0;
        cpgain = 0;
        attr = 0;
        rank = 0;
        eventflag = 0;
        time_type = 0;
        showorder = 0;
        allow_land = 1;
        allow_air = 0;
        allow_water = 0;
        allow_ride = 0;
        auto_attack = 0;
        long_range = 1;
        restrict_corpse = 0;
        allow_forms = 0;
        range.type = 5;
        doenchant = 1;
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        effect = "庇护.sgc";
        pre_skills.push_back(std::pair<ID, int>(0, 1));
    }
    virtual ~Skill1179Stub() {}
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
        PlayerWrapper *v6;
        PlayerWrapper *v7;
        PlayerWrapper *v8;
        float d;
        d = (long double)skill->GetLevel() + 4.0;
        Victim = skill->GetVictim();
        Victim->SetProbability(d);
        v3 = skill->GetVictim();
        v3->SetTime(10000.0);
        v4 = skill->GetVictim();
        v4->SetRatio(0.079999998);
        v5 = skill->GetVictim();
        v5->SetShowicon(0);
        v6 = skill->GetVictim();
        v6->SetAmount(1.0);
        v7 = skill->GetVictim();
        v7->SetValue(1.0);
        v8 = skill->GetVictim();
        v8->SetFastpray2(1);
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
