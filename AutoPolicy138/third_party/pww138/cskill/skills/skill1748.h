#ifndef __CPPGEN_GNET_SKILL1748
#define __CPPGEN_GNET_SKILL1748
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1748 : public Skill
{
public:
    enum { SKILL_ID = 1748 };
    Skill1748() : Skill(SKILL_ID) {}
};
#endif
class Skill1748Stub : public SkillStub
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
            return 201;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            Player = skill->GetPlayer();
            Player->SetDecmp(16.799999);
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
            Player = skill->GetPlayer();
            Player->SetDecmp(67.199997);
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
    Skill1748Stub() : SkillStub(1748)
    {
        cls = 8;
        name = L"真·轮回之握";
        nativename = "真·轮回之握";
        icon = "真轮回之握.dds";
        max_level = 1;
        type = 3;
        apcost = 50;
        arrowcost = 0;
        apgain = 0;
        attr = 1;
        rank = 22;
        eventflag = 0;
        is_senior = 1;
        time_type = 0;
        showorder = 1126;
        allow_land = 1;
        allow_air = 1;
        allow_water = 1;
        allow_ride = 0;
        auto_attack = 0;
        long_range = 0;
        restrict_corpse = 0;
        allow_forms = 1;
        range.type = 0;
        doenchant = 1;
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        restrict_weapons.push_back(0);
        restrict_weapons.push_back(1);
        effect = "剑炎_轮回之握.sgc";
        pre_skills.push_back(std::pair<ID, int>(1581, 10));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill1748Stub() {}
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
        PlayerWrapper *Player;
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
        float d;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        v3 = skill->GetVictim();
        v3->SetTime(7201.0);
        v4 = skill->GetVictim();
        v4->SetShowicon(0);
        v5 = skill->GetVictim();
        v5->SetFix(1);
        Player = skill->GetPlayer();
        if ( Player->GetIsplayer() )
        d = 100.0;
        else
        d = 0.0;
        v7 = skill->GetVictim();
        v7->SetProbability(d);
        v8 = skill->GetVictim();
        v8->SetRatio(0.0);
        v9 = skill->GetVictim();
        v9->SetValue(0.0);
        v10 = skill->GetVictim();
        v10->SetComehere(1);
        v11 = skill->GetVictim();
        v11->SetProbability(100.0);
        v12 = skill->GetVictim();
        v12->SetTime(4201.0);
        v13 = skill->GetVictim();
        v13->SetValue(1.0);
        v14 = skill->GetVictim();
        v14->SetSatirize(1);
        v15 = skill->GetVictim();
        v15->SetProbability(100.0);
        v16 = skill->GetVictim();
        v16->SetTime(20000.0);
        v17 = skill->GetVictim();
        v17->SetAmount(2.0);
        v18 = skill->GetVictim();
        v18->SetBladecharge(1);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 2000000, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
#ifdef _SKILL_SERVER
    int GetAttackspeed(Skill *skill) const
    {
        return 4;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 25000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 801;
    }
    float GetPraydistance(Skill *skill) const
    {
        return 20.0;
    }
    int GetRequiredItem(Skill *skill) const
    {
        static const int array[10] = { 27630, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 100, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 2000000, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
    float GetAttackdistance(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_SERVER
    float GetEffectdistance(Skill *skill) const
    {
        return 25.0;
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
        return 84.0;
    }
    float GetRadius(Skill *skill) const
    {
        return (long double)(skill->GetLevel() + 5);
    }
};
}
#endif
