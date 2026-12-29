#ifndef __CPPGEN_GNET_SKILL1372
#define __CPPGEN_GNET_SKILL1372
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1372 : public Skill
{
public:
    enum { SKILL_ID = 1372 };
    Skill1372() : Skill(SKILL_ID) {}
};
#endif
class Skill1372Stub : public SkillStub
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
            return 400;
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
            return 1000;
        }
        void Calculate(Skill *skill) const
        {
            int Attack;
            int Plus;
            PlayerWrapper *Player;
            PlayerWrapper *v5;
            PlayerWrapper *v6;
            float v7;
            double v8;
            float p;
            Attack = skill->GetAttack();
            if ( Attack <= skill->GetMagicattack() )
            v8 = 0.2 * (double)skill->GetMagicattack();
            else
            v8 = 0.2 * (double)skill->GetAttack();
            p = v8;
            skill->SetPlus(p);
            Plus = skill->GetPlus();
            skill->SetWaterdamage(Plus);
            v7 = (float)(20 * skill->GetLevel() + 80);
            Player = skill->GetPlayer();
            Player->SetDecgp(v7);
            v5 = skill->GetPlayer();
            v5->SetDeccp(100.0);
            v6 = skill->GetPlayer();
            v6->SetPerform(1);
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
    Skill1372Stub() : SkillStub(1372)
    {
        cls = 255;
        name = L"冰封";
        nativename = "冰封";
        icon = "冰封.dds";
        max_level = 10;
        type = 1;
        apcost = 0;
        arrowcost = 0;
        apgain = 0;
        cpgain = 0;
        attr = 4;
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
        allow_forms = 3;
        range.type = 2;
        doenchant = 1;
        dobless = 0;
        commoncooldown = 16;
        commoncooldowntime = 15000;
        effect = "叶舞阵.sgc";
        pre_skills.push_back(std::pair<ID, int>(0, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill1372Stub() {}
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
        float v8;
        float v9;
        float t;
        float d;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        if ( skill->GetLevel() <= 3 )
        {
        t = 4000.0;
        }
        else
        {
        if ( skill->GetLevel() <= 6 )
        {
        v9 = 5000.0;
        }
        else
        {
        if ( skill->GetLevel() > 9 )
        v8 = 7000.0;
        else
        v8 = 6000.0;
        v9 = v8;
        }
        t = v9;
        }
        v3 = skill->GetVictim();
        v3->SetTime(t);
        d = (long double)skill->GetLevel() * 0.02 + 0.1;
        v4 = skill->GetVictim();
        v4->SetRatio(d);
        v5 = skill->GetVictim();
        v5->SetValue(0.0);
        v6 = skill->GetVictim();
        v6->SetFreeze(1);
        return 1;
    }
#endif
#ifdef _SKILL_SERVER
    int GetAttackspeed(Skill *skill) const
    {
        return 4;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 180000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 1000;
    }
    float GetPraydistance(Skill *skill) const
    {
        return 15.0;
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
        return 100.0;
    }
#ifdef _SKILL_SERVER
    int GetEnmity(Skill *skill) const
    {
        return 10;
    }
#endif
    float GetGpcost(Skill *skill) const
    {
        return (long double)(20 * skill->GetLevel() + 80);
    }
    float GetMpcost(Skill *skill) const
    {
        return 0.0;
    }
    float GetRadius(Skill *skill) const
    {
        return 25.0;
    }
};
}
#endif
