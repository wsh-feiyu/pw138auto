#ifndef __CPPGEN_GNET_SKILL1158
#define __CPPGEN_GNET_SKILL1158
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1158 : public Skill
{
public:
    enum { SKILL_ID = 1158 };
    Skill1158() : Skill(SKILL_ID) {}
};
#endif
class Skill1158Stub : public SkillStub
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
            return 2500;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            float dec;
            dec = (long double)(23 * skill->GetLevel() + 313) * 0.2;
            Player = skill->GetPlayer();
            Player->SetDecmp(dec);
            v3 = skill->GetPlayer();
            v3->SetPray(1);
        }
        bool Interrupt(Skill *skill) const
        {
            int Rand;
            Rand = skill->GetRand();
            return Rand < 25 - 5 * skill->GetLevel();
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
            int Level;
            int v4;
            int Magicattack;
            int v6;
            int v7;
            int v8;
            PlayerWrapper *v9;
            float v10;
            float v11;
            float dec;
            float deca;
            float decb;
            dec = (long double)(23 * skill->GetLevel() + 313) * 0.8;
            Player = skill->GetPlayer();
            Player->SetDecmp(dec);
            deca = (long double)skill->GetLevel() * 0.05 + 0.75;
            skill->SetRatio(deca);
            Level = skill->GetLevel();
            v4 = 5 * Level * skill->GetLevel();
            v10 = (float)(159 * skill->GetLevel() + v4 + 4029);
            skill->SetPlus(v10);
            Magicattack = skill->GetMagicattack();
            skill->SetEarthdamage(Magicattack);
            decb = (long double)skill->GetLevel() * 0.05 + 0.75;
            skill->SetRatio(decb);
            v6 = skill->GetLevel();
            v7 = 5 * v6 * skill->GetLevel();
            v11 = (float)(159 * skill->GetLevel() + v7 + 4029);
            skill->SetPlus(v11);
            v8 = skill->GetMagicattack();
            skill->SetDamage(v8);
            v9 = skill->GetPlayer();
            v9->SetPerform(1);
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
    Skill1158Stub() : SkillStub(1158)
    {
        cls = 2;
        name = L"熔岩爆裂";
        nativename = "熔岩爆裂";
        icon = "熔岩爆发.dds";
        max_level = 10;
        type = 1;
        apcost = 200;
        arrowcost = 0;
        apgain = 0;
        attr = 6;
        rank = 6;
        eventflag = 0;
        time_type = 0;
        showorder = 1828;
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
        restrict_weapons.push_back(21527);
        effect = "巫师_土灵.sgc";
        pre_skills.push_back(std::pair<ID, int>(1155, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill1158Stub() {}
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
        double Earthdamage;
        float d;
        float da;
        d = (long double)(4 * skill->GetLevel()) + 35.0;
        Victim = skill->GetVictim();
        Victim->SetProbability(d);
        v3 = skill->GetVictim();
        v3->SetTime(15000.0);
        v4 = skill->GetVictim();
        v4->SetShowicon(0);
        Earthdamage = (double)skill->GetEarthdamage();
        da = ((long double)skill->GetLevel() * 0.03 + 0.3) * Earthdamage;
        v5 = skill->GetVictim();
        v5->SetAmount(da);
        v6 = skill->GetVictim();
        v6->SetFallen(1);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 87000, 104000, 125000, 151000, 181000, 239000, 327000, 440000, 586000, 773000 };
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
        return 30000;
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
        static const int array[10] = { 59, 62, 65, 68, 71, 74, 77, 80, 83, 86 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 120000, 140000, 170000, 200000, 240000, 320000, 440000, 590000, 790000, 1050000 };
        return array[skill->GetLevel() - 1];
    }
    float GetAttackdistance(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_SERVER
    float GetEffectdistance(Skill *skill) const
    {
        return (long double)skill->GetLevel() * 0.9 + 30.0;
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
        return 100;
    }
#endif
    float GetGpcost(Skill *skill) const
    {
        return 0.0;
    }
    float GetMpcost(Skill *skill) const
    {
        return (long double)(23 * skill->GetLevel() + 313);
    }
    float GetRadius(Skill *skill) const
    {
        return 10.0;
    }
};
}
#endif
