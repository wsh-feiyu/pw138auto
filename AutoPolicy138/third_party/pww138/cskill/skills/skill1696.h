#ifndef __CPPGEN_GNET_SKILL1696
#define __CPPGEN_GNET_SKILL1696
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1696 : public Skill
{
public:
    enum { SKILL_ID = 1696 };
    Skill1696() : Skill(SKILL_ID) {}
};
#endif
class Skill1696Stub : public SkillStub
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
            return 350;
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
            return 750;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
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
    Skill1696Stub() : SkillStub(1696)
    {
        cls = 127;
        name = L"堕落之刺";
        nativename = "堕落之刺";
        icon = "圆月横扫.dds";
        max_level = 10;
        type = 3;
        apcost = 0;
        arrowcost = 0;
        apgain = 12;
        cpgain = 0;
        attr = 1;
        rank = 0;
        eventflag = 0;
        time_type = 0;
        showorder = 1102;
        allow_land = 1;
        allow_air = 1;
        allow_water = 1;
        allow_ride = 0;
        auto_attack = 1;
        long_range = 0;
        restrict_corpse = 0;
        allow_forms = 1;
        range.type = 2;
        doenchant = 1;
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        effect = "剑灵_虚空剑劲.sgc";
        pre_skills.push_back(std::pair<ID, int>(0, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill1696Stub() {}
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
        PlayerWrapper *v6;
        PlayerWrapper *v7;
        PlayerWrapper *v8;
        PlayerWrapper *v9;
        PlayerWrapper *v10;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        v3 = skill->GetVictim();
        v3->SetRatio(100.0);
        v4 = skill->GetVictim();
        v4->SetAmount(1000000.0);
        v5 = skill->GetVictim();
        v5->SetValue(0.0);
        v6 = skill->GetVictim();
        v6->SetTriggerbladecharge(1);
        v7 = skill->GetVictim();
        v7->SetProbability(100.0);
        v8 = skill->GetVictim();
        v8->SetTime(3000.0);
        v9 = skill->GetVictim();
        v9->SetShowicon(0);
        v10 = skill->GetVictim();
        v10->SetDizzy(1);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 100, 850, 2100, 4100, 7000, 10900, 16100, 23000, 32000, 44100 };
        return array[skill->GetLevel() - 1];
    }
#ifdef _SKILL_SERVER
    int GetAttackspeed(Skill *skill) const
    {
        return 7;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 0;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 750;
    }
    float GetPraydistance(Skill *skill) const
    {
        return 45.0;
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 3, 8, 13, 18, 23, 28, 33, 38, 43, 48 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 100, 850, 2400, 4900, 8600, 14000, 21000, 30000, 42000, 58000 };
        return array[skill->GetLevel() - 1];
    }
    float GetAttackdistance(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_SERVER
    float GetEffectdistance(Skill *skill) const
    {
        return 11.7;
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
        return 50.0;
    }
};
}
#endif
