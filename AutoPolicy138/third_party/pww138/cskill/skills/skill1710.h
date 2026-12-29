#ifndef __CPPGEN_GNET_SKILL1710
#define __CPPGEN_GNET_SKILL1710
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1710 : public Skill
{
public:
    enum { SKILL_ID = 1710 };
    Skill1710() : Skill(SKILL_ID) {}
};
#endif
class Skill1710Stub : public SkillStub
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
            return 267;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            Player = skill->GetPlayer();
            Player->SetDecmp(12.8);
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
            return 667;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            int Attack;
            PlayerWrapper *v4;
            Player = skill->GetPlayer();
            Player->SetDecmp(51.200001);
            skill->SetPlus(5692.0);
            skill->SetRatio(1.0);
            Attack = skill->GetAttack();
            skill->SetDamage(Attack);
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
    Skill1710Stub() : SkillStub(1710)
    {
        cls = 8;
        name = L"真·蚀骨冥刃";
        nativename = "真·蚀骨冥刃";
        icon = "真蚀骨冥刃.dds";
        max_level = 1;
        type = 1;
        apcost = 0;
        arrowcost = 0;
        apgain = 10;
        attr = 1;
        rank = 20;
        eventflag = 0;
        is_senior = 1;
        time_type = 0;
        showorder = 1104;
        allow_land = 1;
        allow_air = 1;
        allow_water = 1;
        allow_ride = 0;
        auto_attack = 1;
        long_range = 0;
        restrict_corpse = 0;
        allow_forms = 1;
        range.type = 0;
        doenchant = 1;
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        restrict_weapons.push_back(1);
        effect = "剑灵_九宫剑咒.sgc";
        pre_skills.push_back(std::pair<ID, int>(1513, 10));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill1710Stub() {}
#ifdef _SKILL_SERVER
    float GetHitrate(Skill *skill) const
    {
        return (long double)skill->GetLevel() * 0.15 + 2.0;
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
        float d;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        v3 = skill->GetVictim();
        v3->SetTime(20000.0);
        d = (long double)skill->GetT2() * 0.01 + 2.0;
        v4 = skill->GetVictim();
        v4->SetAmount(d);
        v5 = skill->GetVictim();
        v5->SetBladecharge(1);
        v6 = skill->GetVictim();
        v6->SetProbability(100.0);
        v7 = skill->GetVictim();
        v7->SetTime(20000.0);
        v8 = skill->GetVictim();
        v8->SetRatio(0.33000001);
        v9 = skill->GetVictim();
        v9->SetShowicon(0);
        v10 = skill->GetVictim();
        v10->SetDecdefence(1);
        v11 = skill->GetVictim();
        v11->SetProbability(100.0);
        v12 = skill->GetVictim();
        v12->SetTime(20000.0);
        v13 = skill->GetVictim();
        v13->SetRatio(0.30000001);
        v14 = skill->GetVictim();
        v14->SetShowicon(0);
        v15 = skill->GetVictim();
        v15->SetAmount(0.30000001);
        v16 = skill->GetVictim();
        v16->SetValue(0.0);
        v17 = skill->GetVictim();
        v17->SetDeformity(1);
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
        return 8;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 6000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 667;
    }
    float GetPraydistance(Skill *skill) const
    {
        PlayerWrapper *Player;
        Player = skill->GetPlayer();
        return Player->GetRange();
    }
    int GetRequiredItem(Skill *skill) const
    {
        static const int array[10] = { 27616, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 89, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 1000000, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
    float GetAttackdistance(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_SERVER
    float GetEffectdistance(Skill *skill) const
    {
        return 15.0;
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
        return 64.0;
    }
    float GetRadius(Skill *skill) const
    {
        return 0.0;
    }
};
}
#endif
