#ifndef __CPPGEN_GNET_SKILL1535
#define __CPPGEN_GNET_SKILL1535
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1535 : public Skill
{
public:
    enum { SKILL_ID = 1535 };
    Skill1535() : Skill(SKILL_ID) {}
};
#endif
class Skill1535Stub : public SkillStub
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
            Player->SetDecmp(70.0);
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
            Player->SetDecmp(280.0);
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
    Skill1535Stub() : SkillStub(1535)
    {
        cls = 8;
        name = L"震魂引";
        nativename = "震魂引";
        icon = "震魂引.dds";
        max_level = 1;
        type = 3;
        apcost = 200;
        arrowcost = 0;
        apgain = 0;
        attr = 1;
        rank = 8;
        eventflag = 0;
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
        range.type = 3;
        doenchant = 1;
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        restrict_weapons.push_back(1);
        effect = "剑灵_破风剑气.sgc";
        pre_skills.push_back(std::pair<ID, int>(0, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill1535Stub() {}
#ifdef _SKILL_SERVER
    float GetHitrate(Skill *skill) const
    {
        return 3.0;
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
        float d;
        Victim = skill->GetVictim();
        Victim->SetProbability(90.0);
        v3 = skill->GetVictim();
        v3->SetTime(4000.0);
        v4 = skill->GetVictim();
        v4->SetShowicon(0);
        v5 = skill->GetVictim();
        v5->SetDizzy(1);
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
        v12->SetTime(20000.0);
        v13 = skill->GetVictim();
        v13->SetAmount(5.0);
        v14 = skill->GetVictim();
        v14->SetBladecharge(1);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 45000000, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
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
        return 180000;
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
        static const int array[10] = { 27587, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 119, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 45000000, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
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
        return 20;
    }
#endif
    float GetGpcost(Skill *skill) const
    {
        return 0.0;
    }
    float GetMpcost(Skill *skill) const
    {
        return 350.0;
    }
    float GetRadius(Skill *skill) const
    {
        return 10.0;
    }
};
}
#endif
