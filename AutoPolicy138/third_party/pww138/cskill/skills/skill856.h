#ifndef __CPPGEN_GNET_SKILL856
#define __CPPGEN_GNET_SKILL856
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill856 : public Skill
{
public:
    enum { SKILL_ID = 856 };
    Skill856() : Skill(SKILL_ID) {}
};
#endif
class Skill856Stub : public SkillStub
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
            return 400;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            Player = skill->GetPlayer();
            Player->SetDecmp(20.0);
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
            return 1;
        }
        int GetTime(Skill *skill) const
        {
            return 1500;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            int Attack;
            PlayerWrapper *v4;
            Player = skill->GetPlayer();
            Player->SetDecmp(180.0);
            Attack = skill->GetAttack();
            skill->SetDamage(26 * Attack / 10);
            v4 = skill->GetPlayer();
            v4->SetPerform(1);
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
    Skill856Stub() : SkillStub(856)
    {
        cls = 0;
        name = L"雷霆震击";
        nativename = "雷霆震击";
        icon = "雷霆震击.dds";
        max_level = 1;
        type = 1;
        apcost = 100;
        arrowcost = 0;
        apgain = 0;
        attr = 1;
        rank = 8;
        eventflag = 0;
        time_type = 0;
        showorder = 2152;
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
        dobless = 1;
        commoncooldown = 0;
        commoncooldowntime = 0;
        restrict_weapons.push_back(182);
        effect = "雷霆震击.sgc";
        pre_skills.push_back(std::pair<ID, int>(0, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill856Stub() {}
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
        PlayerWrapper *v20;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        v3 = skill->GetVictim();
        v3->SetTime(10000.0);
        v4 = skill->GetVictim();
        v4->SetRatio(0.30000001);
        v5 = skill->GetVictim();
        v5->SetShowicon(0);
        v6 = skill->GetVictim();
        v6->SetSlow(1);
        v7 = skill->GetVictim();
        v7->SetProbability(100.0);
        v8 = skill->GetVictim();
        v8->SetTime(10000.0);
        v9 = skill->GetVictim();
        v9->SetRatio(0.5);
        v10 = skill->GetVictim();
        v10->SetShowicon(0);
        v11 = skill->GetVictim();
        v11->SetSlowpray(1);
        v12 = skill->GetVictim();
        v12->SetProbability(100.0);
        v13 = skill->GetVictim();
        v13->SetTime(10000.0);
        v14 = skill->GetVictim();
        v14->SetRatio(0.30000001);
        v15 = skill->GetVictim();
        v15->SetShowicon(0);
        v16 = skill->GetVictim();
        v16->SetSlowattack(1);
        v17 = skill->GetVictim();
        v17->SetProbability(100.0);
        v18 = skill->GetVictim();
        v18->SetTime(6000.0);
        v19 = skill->GetVictim();
        v19->SetShowicon(0);
        v20 = skill->GetVictim();
        v20->SetFix(1);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 1000000, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
#ifdef _SKILL_SERVER
    int GetAttackspeed(Skill *skill) const
    {
        return 24;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 120000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 1500;
    }
    float GetPraydistance(Skill *skill) const
    {
        return 12.0;
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 79, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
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
        PlayerWrapper *v5;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        v3 = skill->GetVictim();
        v3->SetTime(6000.0);
        v4 = skill->GetVictim();
        v4->SetShowicon(0);
        v5 = skill->GetVictim();
        v5->SetFix(1);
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
        return 0.0;
    }
    float GetMpcost(Skill *skill) const
    {
        return 200.0;
    }
    float GetRadius(Skill *skill) const
    {
        return 15.0;
    }
};
}
#endif
