#ifndef __CPPGEN_GNET_SKILL99
#define __CPPGEN_GNET_SKILL99
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill99 : public Skill
{
public:
    enum { SKILL_ID = 99 };
    Skill99() : Skill(SKILL_ID) {}
};
#endif
class Skill99Stub : public SkillStub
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
            return 5000;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            float dec;
            dec = (long double)(18 * skill->GetLevel() + 336) * 0.2;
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
            return 1400;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            int Magicattack;
            PlayerWrapper *v4;
            double v5;
            double v6;
            float dec;
            float deca;
            float decb;
            dec = (long double)(18 * skill->GetLevel() + 336) * 0.8;
            Player = skill->GetPlayer();
            Player->SetDecmp(dec);
            v6 = (long double)skill->GetLevel() * 5.4;
            v5 = (long double)skill->GetLevel() * v6;
            deca = (long double)skill->GetLevel() * 339.8 + v5 + 4462.4;
            skill->SetPlus(deca);
            decb = (long double)skill->GetLevel() * 0.25 + 2.5;
            skill->SetRatio(decb);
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
    Skill99Stub() : SkillStub(99)
    {
        cls = 1;
        name = L"泰山压顶";
        nativename = "泰山压顶";
        icon = "泰山压顶.dds";
        max_level = 10;
        type = 1;
        apcost = 200;
        arrowcost = 0;
        apgain = 0;
        attr = 6;
        rank = 6;
        eventflag = 0;
        time_type = 0;
        showorder = 1224;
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
        restrict_weapons.push_back(0);
        restrict_weapons.push_back(292);
        effect = "泰山压顶.sgc";
        pre_skills.push_back(std::pair<ID, int>(184, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill99Stub() {}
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
        float v7;
        float d;
        d = (long double)skill->GetLevel() + 85.0;
        Victim = skill->GetVictim();
        Victim->SetProbability(d);
        v7 = (float)(300 * skill->GetLevel() + 4000);
        v3 = skill->GetVictim();
        v3->SetTime(v7);
        v4 = skill->GetVictim();
        v4->SetShowicon(0);
        v5 = skill->GetVictim();
        v5->SetDizzy(1);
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
        return 31;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 30000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 1400;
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
        return (long double)skill->GetLevel() * 0.4 + 4.0;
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
        return 1000 * skill->GetLevel();
    }
#endif
    float GetGpcost(Skill *skill) const
    {
        return 0.0;
    }
    float GetMpcost(Skill *skill) const
    {
        return (long double)(18 * skill->GetLevel() + 336);
    }
    float GetRadius(Skill *skill) const
    {
        return (long double)skill->GetLevel() * 0.4 + 8.0;
    }
};
}
#endif
