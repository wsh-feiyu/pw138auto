#ifndef __CPPGEN_GNET_SKILL10
#define __CPPGEN_GNET_SKILL10
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill10 : public Skill
{
public:
    enum { SKILL_ID = 10 };
    Skill10() : Skill(SKILL_ID) {}
};
#endif
class Skill10Stub : public SkillStub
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
            return 1000;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            float dec;
            dec = ((long double)(18 * skill->GetLevel()) + 50.4) * 0.2;
            Player = skill->GetPlayer();
            Player->SetDecmp(dec);
            v3 = skill->GetPlayer();
            v3->SetPray(1);
        }
        bool Interrupt(Skill *skill) const
        {
            int Rand;
            Rand = skill->GetRand();
            return Rand < 25 - 2 * skill->GetLevel();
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
            PlayerWrapper *Player;
            int Magicattack;
            PlayerWrapper *v4;
            float dec;
            dec = ((long double)(18 * skill->GetLevel()) + 50.4) * 0.8;
            Player = skill->GetPlayer();
            Player->SetDecmp(dec);
            skill->SetPlus(0.0);
            skill->SetRatio(0.0);
            Magicattack = skill->GetMagicattack();
            skill->SetEarthdamage(Magicattack);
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
    Skill10Stub() : SkillStub(10)
    {
        cls = 1;
        name = L"沙陷";
        nativename = "沙陷";
        icon = "沙陷.dds";
        max_level = 10;
        type = 1;
        apcost = 0;
        arrowcost = 0;
        apgain = 10;
        attr = 6;
        rank = 2;
        eventflag = 0;
        time_type = 0;
        showorder = 1220;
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
        restrict_weapons.push_back(292);
        restrict_weapons.push_back(0);
        effect = "沙陷.sgc";
        pre_skills.push_back(std::pair<ID, int>(181, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill10Stub() {}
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
        int Level;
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
        double v18;
        float d;
        float da;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        v3 = skill->GetVictim();
        v3->SetTime(15000.0);
        v4 = skill->GetVictim();
        v4->SetShowicon(0);
        Level = skill->GetLevel();
        v18 = (double)(10 * skill->GetLevel() * Level);
        d = (long double)skill->GetLevel() * 209.3 + v18 + 507.8;
        v6 = skill->GetVictim();
        v6->SetAmount(d);
        v7 = skill->GetVictim();
        v7->SetFallen(1);
        v8 = skill->GetVictim();
        v8->SetProbability(90.0);
        v9 = skill->GetVictim();
        v9->SetTime(15000.0);
        v10 = skill->GetVictim();
        v10->SetRatio(0.15000001);
        v11 = skill->GetVictim();
        v11->SetShowicon(0);
        v12 = skill->GetVictim();
        v12->SetSlow(1);
        da = (long double)skill->GetLevel() + 5.0;
        v13 = skill->GetVictim();
        v13->SetProbability(da);
        v14 = skill->GetVictim();
        v14->SetTime(4000.0);
        v15 = skill->GetVictim();
        v15->SetShowicon(0);
        v16 = skill->GetVictim();
        v16->SetFix(1);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 4600, 7700, 11800, 17300, 24600, 34200, 47000, 64000, 87000, 118000 };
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
        return 8000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 1000;
    }
    float GetPraydistance(Skill *skill) const
    {
        return (long double)skill->GetLevel() * 0.9 + 19.5;
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 19, 24, 29, 34, 39, 44, 49, 54, 59, 64 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 5600, 9500, 15000, 22000, 32000, 45000, 62000, 85000, 120000, 160000 };
        return array[skill->GetLevel() - 1];
    }
    float GetAttackdistance(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_SERVER
    float GetEffectdistance(Skill *skill) const
    {
        return (long double)(skill->GetLevel() + 25);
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
        return (long double)(18 * skill->GetLevel()) + 50.4;
    }
    float GetRadius(Skill *skill) const
    {
        return 0.0;
    }
};
}
#endif
