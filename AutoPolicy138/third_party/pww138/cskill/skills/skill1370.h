#ifndef __CPPGEN_GNET_SKILL1370
#define __CPPGEN_GNET_SKILL1370
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1370 : public Skill
{
public:
    enum { SKILL_ID = 1370 };
    Skill1370() : Skill(SKILL_ID) {}
};
#endif
class Skill1370Stub : public SkillStub
{
public:
#ifdef _SKILL_SERVER
    class State1 : public SkillStub::State
    {
    public:
        bool Loop(Skill *skill) const
        {
            return 0;
        }
        bool Quit(Skill *skill) const
        {
            return 0;
        }
        bool Skip(Skill *skill) const
        {
            return 0;
        }
        bool Bypass(Skill *skill) const
        {
            return 0;
        }
        bool Cancel(Skill *skill) const
        {
            return 1;
        }
        int GetTime(Skill *skill) const
        {
            return 0;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            float v4;
            v4 = (float)(10 * skill->GetLevel() + 40);
            Player = skill->GetPlayer();
            Player->SetDecgp(v4);
            v3 = skill->GetPlayer();
            v3->SetPerform(1);
        }
        bool Interrupt(Skill *skill) const
        {
            return 0;
        }
    };
#endif
    Skill1370Stub() : SkillStub(1370)
    {
        cls = 255;
        name = L"幻影";
        nativename = "幻影";
        icon = "幻影.dds";
        max_level = 10;
        type = 3;
        apcost = 0;
        arrowcost = 0;
        apgain = 0;
        cpgain = 10;
        attr = 3;
        rank = 0;
        eventflag = 0;
        time_type = 1;
        showorder = 0;
        allow_land = 1;
        allow_air = 1;
        allow_water = 1;
        allow_ride = 0;
        auto_attack = 0;
        long_range = 0;
        restrict_corpse = 0;
        allow_forms = 3;
        range.type = 2;
        doenchant = 1;
        dobless = 1;
        commoncooldown = 16;
        commoncooldowntime = 3000;
        effect = "";
        pre_skills.push_back(std::pair<ID, int>(0, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
#endif
    }
    virtual ~Skill1370Stub() {}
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
        float d;
        d = (long double)(5 * skill->GetLevel()) + 50.0;
        Victim = skill->GetVictim();
        Victim->SetProbability(d);
        v3 = skill->GetVictim();
        v3->SetClearaggro(1);
        return 1;
    }
#endif
#ifdef _SKILL_SERVER
    int GetAttackspeed(Skill *skill) const
    {
        return 1;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 60000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 0;
    }
    float GetPraydistance(Skill *skill) const
    {
        return 40.0;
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
#ifdef _SKILL_SERVER
    bool BlessMe(Skill *skill) const
    {
        PlayerWrapper *Victim;
        PlayerWrapper *v3;
        PlayerWrapper *v4;
        float v6;
        float v7;
        float t;
        if ( skill->GetLevel() <= 3 )
        {
        t = 3000.0;
        }
        else
        {
        if ( skill->GetLevel() <= 6 )
        {
        v7 = 4000.0;
        }
        else
        {
        if ( skill->GetLevel() > 9 )
        v6 = 6000.0;
        else
        v6 = 5000.0;
        v7 = v6;
        }
        t = v7;
        }
        Victim = skill->GetVictim();
        Victim->SetTime(t);
        v3 = skill->GetVictim();
        v3->SetValue(0.0);
        v4 = skill->GetVictim();
        v4->SetForbidbeselected(1);
        return 1;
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
        return (long double)(10 * skill->GetLevel() + 40);
    }
    float GetMpcost(Skill *skill) const
    {
        return 0.0;
    }
    float GetRadius(Skill *skill) const
    {
        return 30.0;
    }
};
}
#endif
