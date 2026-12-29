#ifndef __CPPGEN_GNET_SKILL1536
#define __CPPGEN_GNET_SKILL1536
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1536 : public Skill
{
public:
    enum { SKILL_ID = 1536 };
    Skill1536() : Skill(SKILL_ID) {}
};
#endif
class Skill1536Stub : public SkillStub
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
            return 300;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            float dec;
            dec = (long double)(6 * skill->GetLevel() + 13) * 0.2;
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
            return 200;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            float dec;
            dec = (long double)(6 * skill->GetLevel() + 13) * 0.8;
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
    Skill1536Stub() : SkillStub(1536)
    {
        cls = 8;
        name = L"锁喉手";
        nativename = "锁喉手";
        icon = "锁喉手.dds";
        max_level = 10;
        type = 3;
        apcost = 0;
        arrowcost = 0;
        apgain = 10;
        attr = 1;
        rank = 2;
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
        range.type = 0;
        doenchant = 1;
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        restrict_weapons.push_back(0);
        restrict_weapons.push_back(1);
        effect = "剑灵_血牙剑气.sgc";
        pre_skills.push_back(std::pair<ID, int>(1555, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill1536Stub() {}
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
        PlayerWrapper *v10;
        PlayerWrapper *v11;
        PlayerWrapper *v12;
        PlayerWrapper *v13;
        PlayerWrapper *v14;
        PlayerWrapper *v15;
        PlayerWrapper *v16;
        PlayerWrapper *v17;
        float v19;
        float d;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        v3 = skill->GetVictim();
        v3->SetTime(3200.0);
        v4 = skill->GetVictim();
        v4->SetShowicon(0);
        v5 = skill->GetVictim();
        v5->SetSealed(1);
        v6 = skill->GetVictim();
        v6->SetProbability(100.0);
        v19 = (float)(300 * skill->GetLevel() + 3200);
        v7 = skill->GetVictim();
        v7->SetTime(v19);
        v8 = skill->GetVictim();
        v8->SetRatio(0.30000001);
        v9 = skill->GetVictim();
        v9->SetShowicon(0);
        v10 = skill->GetVictim();
        v10->SetSlowpray(1);
        v11 = skill->GetVictim();
        v11->SetProbability(100.0);
        v12 = skill->GetVictim();
        v12->SetTime(20000.0);
        v13 = skill->GetVictim();
        v13->SetAmount(1.0);
        v14 = skill->GetVictim();
        v14->SetBladecharge(1);
        d = (float)skill->GetT2();
        v15 = skill->GetVictim();
        v15->SetProbability(d);
        v16 = skill->GetVictim();
        v16->SetValue(-25.0);
        v17 = skill->GetVictim();
        v17->SetIncap(1);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 9200, 13900, 20000, 28100, 38900, 53200, 72400, 98300, 133000, 181000 };
        return array[skill->GetLevel() - 1];
    }
#ifdef _SKILL_SERVER
    int GetAttackspeed(Skill *skill) const
    {
        return 5;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 20000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 200;
    }
    float GetPraydistance(Skill *skill) const
    {
        return 20.0;
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 26, 31, 36, 41, 46, 51, 56, 61, 66, 71 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 12000, 18000, 26000, 37000, 51000, 70000, 96000, 130000, 180000, 240000 };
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
        return 20;
    }
#endif
    float GetGpcost(Skill *skill) const
    {
        return 0.0;
    }
    float GetMpcost(Skill *skill) const
    {
        return (long double)(6 * skill->GetLevel() + 13);
    }
    float GetRadius(Skill *skill) const
    {
        return 10.0;
    }
};
}
#endif
