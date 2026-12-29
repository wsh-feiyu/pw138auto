#ifndef __CPPGEN_GNET_SKILL1845
#define __CPPGEN_GNET_SKILL1845
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1845 : public Skill
{
public:
    enum { SKILL_ID = 1845 };
    Skill1845() : Skill(SKILL_ID) {}
};
#endif
class Skill1845Stub : public SkillStub
{
public:
#ifdef _SKILL_SERVER
#endif
    Skill1845Stub() : SkillStub(1845)
    {
        cls = 8;
        name = L"真剑刃风暴（效果专用） ";
        nativename = "真剑刃风暴（效果专用） ";
        icon = "";
        max_level = 1;
        type = 3;
        apcost = 20;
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
        range.type = 2;
        doenchant = 1;
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        effect = "武侠_狂风.sgc";
        pre_skills.push_back(std::pair<ID, int>(0, 1));
#ifdef _SKILL_SERVER
#endif
    }
    virtual ~Skill1845Stub() {}
#ifdef _SKILL_SERVER
    float GetHitrate(Skill *skill) const
    {
        return (long double)skill->GetLevel() * 0.05 + 1.7;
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
        PlayerWrapper *v9;
        PlayerWrapper *v10;
        PlayerWrapper *v11;
        PlayerWrapper *v12;
        PlayerWrapper *v13;
        PlayerWrapper *v14;
        PlayerWrapper *v15;
        PlayerWrapper *v16;
        PlayerWrapper *v17;
        PlayerWrapper *v18;
        PlayerWrapper *v19;
        float v21;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        v3 = skill->GetVictim();
        v3->SetRatio(0.15000001);
        v21 = (float)(7 * skill->GetT0() / 20 + 1770);
        v4 = skill->GetVictim();
        v4->SetValue(v21);
        v5 = skill->GetVictim();
        v5->SetPhysichurt2(1);
        v6 = skill->GetVictim();
        v6->SetProbability(66.0);
        v7 = skill->GetVictim();
        v7->SetTime(20000.0);
        v8 = skill->GetVictim();
        v8->SetAmount(1.0);
        v9 = skill->GetVictim();
        v9->SetBladecharge(1);
        v10 = skill->GetVictim();
        v10->SetProbability(100.0);
        v11 = skill->GetVictim();
        v11->SetTime(2000.0);
        v12 = skill->GetVictim();
        v12->SetRatio(4000.0);
        v13 = skill->GetVictim();
        v13->SetAmount(1728.0);
        v14 = skill->GetVictim();
        v14->SetValue(15.0);
        v15 = skill->GetVictim();
        v15->SetReducecdondeath(1);
        v16 = skill->GetVictim();
        v16->SetProbability(20.0);
        v17 = skill->GetVictim();
        v17->SetTime(2000.0);
        v18 = skill->GetVictim();
        v18->SetShowicon(0);
        v19 = skill->GetVictim();
        v19->SetDizzy(1);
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
        return 10;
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
        return 8.0;
    }
};
}
#endif
