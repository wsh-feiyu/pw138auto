#ifndef __CPPGEN_GNET_SKILL1331
#define __CPPGEN_GNET_SKILL1331
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1331 : public Skill
{
public:
    enum { SKILL_ID = 1331 };
    Skill1331() : Skill(SKILL_ID) {}
};
#endif
class Skill1331Stub : public SkillStub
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
            return 0;
        }
        int GetTime(Skill *skill) const
        {
            return 0;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            Player = skill->GetPlayer();
            Player->SetPray(1);
        }
        bool Interrupt(Skill *skill) const
        {
            return 0;
        }
    };
    class State2 : public SkillStub::State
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
            return 0;
        }
        int GetTime(Skill *skill) const
        {
            return 50;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            skill->SetDamage(100);
            Player = skill->GetPlayer();
            Player->SetPerform(1);
        }
        bool Interrupt(Skill *skill) const
        {
            return 0;
        }
    };
    class State3 : public SkillStub::State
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
            return 0;
        }
        int GetTime(Skill *skill) const
        {
            return 0;
        }
        void Calculate(Skill *skill) const
        {
            ;
        }
        bool Interrupt(Skill *skill) const
        {
            return 0;
        }
    };
#endif
    Skill1331Stub() : SkillStub(1331)
    {
        cls = 127;
        name = L"PQ旱魃线形物伤";
        nativename = "PQ旱魃线形物伤";
        icon = "";
        max_level = 10;
        type = 1;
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
        allow_air = 0;
        allow_water = 0;
        allow_ride = 0;
        auto_attack = 0;
        long_range = 0;
        restrict_corpse = 0;
        allow_forms = 1;
        range.type = 1;
        doenchant = 1;
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        effect = "流星锤.sgc";
        pre_skills.push_back(std::pair<ID, int>(0, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill1331Stub() {}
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
        PlayerWrapper *Player;
        PlayerWrapper *Victim;
        PlayerWrapper *v4;
        PlayerWrapper *v5;
        PlayerWrapper *v6;
        PlayerWrapper *v7;
        PlayerWrapper *v8;
        PlayerWrapper *v9;
        PlayerWrapper *v10;
        double v12;
        double v13;
        float d;
        float da;
        v13 = (long double)skill->GetLevel() * 0.1;
        Player = skill->GetPlayer();
        d = (long double)Player->GetMaxhp() * v13;
        Victim = skill->GetVictim();
        Victim->SetValue(d);
        v4 = skill->GetVictim();
        v4->SetDirecthurt(1);
        v5 = skill->GetVictim();
        v5->SetProbability(100.0);
        v6 = skill->GetVictim();
        v6->SetTime(6000.0);
        v7 = skill->GetVictim();
        v7->SetShowicon(0);
        v12 = (long double)skill->GetLevel() * 0.04;
        v8 = skill->GetPlayer();
        da = (long double)v8->GetMaxhp() * v12;
        v9 = skill->GetVictim();
        v9->SetAmount(da);
        v10 = skill->GetVictim();
        v10->SetForcebleeding(1);
        return 1;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 0;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 50;
    }
    float GetPraydistance(Skill *skill) const
    {
        return 60.0;
    }
    float GetAttackdistance(Skill *skill) const
    {
        return 60.0;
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
        return 6.0;
    }
};
}
#endif
