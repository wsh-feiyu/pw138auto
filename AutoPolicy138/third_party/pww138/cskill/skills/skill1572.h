#ifndef __CPPGEN_GNET_SKILL1572
#define __CPPGEN_GNET_SKILL1572
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1572 : public Skill
{
public:
    enum { SKILL_ID = 1572 };
    Skill1572() : Skill(SKILL_ID) {}
};
#endif
class Skill1572Stub : public SkillStub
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
            return 1201;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            float dec;
            dec = (long double)(20 * skill->GetLevel() + 68) * 0.2;
            Player = skill->GetPlayer();
            Player->SetDecmp(dec);
            v3 = skill->GetPlayer();
            v3->SetPray(1);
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
            return 801;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            float dec;
            dec = (long double)(20 * skill->GetLevel() + 68) * 0.8;
            Player = skill->GetPlayer();
            Player->SetDecmp(dec);
            v3 = skill->GetPlayer();
            v3->SetPerform(1);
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
    Skill1572Stub() : SkillStub(1572)
    {
        cls = 9;
        name = L"悟道之心";
        nativename = "悟道之心";
        icon = "悟道之心.dds";
        max_level = 10;
        type = 2;
        apcost = 0;
        arrowcost = 0;
        apgain = 10;
        attr = 4;
        rank = 4;
        eventflag = 0;
        time_type = 0;
        showorder = 1807;
        allow_land = 1;
        allow_air = 1;
        allow_water = 1;
        allow_ride = 0;
        auto_attack = 0;
        long_range = 0;
        restrict_corpse = 0;
        allow_forms = 1;
        range.type = 5;
        doenchant = 1;
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        restrict_weapons.push_back(292);
        restrict_weapons.push_back(0);
        effect = "巫师_生命气泡.sgc";
        pre_skills.push_back(std::pair<ID, int>(1570, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill1572Stub() {}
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
        PlayerWrapper *v9;
        float v11;
        float v12;
        double v13;
        float d;
        v11 = (float)(200 * skill->GetLevel() + 5000);
        Victim = skill->GetVictim();
        Victim->SetTime(v11);
        v3 = skill->GetVictim();
        v3->SetShowicon(0);
        v4 = skill->GetVictim();
        v4->SetFreemove(1);
        v5 = skill->GetVictim();
        v5->SetProbability(100.0);
        v12 = (float)(200 * skill->GetLevel() + 5000);
        v6 = skill->GetVictim();
        v6->SetTime(v12);
        v13 = (long double)skill->GetLevel() * 0.01 + 0.1;
        d = (long double)skill->GetT2() * 0.002 + v13;
        v7 = skill->GetVictim();
        v7->SetRatio(d);
        v8 = skill->GetVictim();
        v8->SetShowicon(0);
        v9 = skill->GetVictim();
        v9->SetSpeedup(1);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 32000, 38000, 56600, 72400, 92400, 118000, 151000, 192000, 295000, 440000 };
        return array[skill->GetLevel() - 1];
    }
#ifdef _SKILL_SERVER
    int GetAttackspeed(Skill *skill) const
    {
        return 1;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 20000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 801;
    }
    float GetPraydistance(Skill *skill) const
    {
        return 20.0;
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 44, 48, 52, 56, 60, 64, 68, 72, 76, 80 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 42000, 53000, 56600, 72400, 92400, 118000, 151000, 192000, 295000, 440000 };
        return array[skill->GetLevel() - 1];
    }
    float GetAttackdistance(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_SERVER
    float GetEffectdistance(Skill *skill) const
    {
        return 30.0;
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
        return (long double)(20 * skill->GetLevel() + 68);
    }
    float GetRadius(Skill *skill) const
    {
        return (long double)(skill->GetLevel() + 10);
    }
};
}
#endif
