#ifndef __CPPGEN_GNET_SKILL72
#define __CPPGEN_GNET_SKILL72
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill72 : public Skill
{
public:
    enum { SKILL_ID = 72 };
    Skill72() : Skill(SKILL_ID) {}
};
#endif
class Skill72Stub : public SkillStub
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
            return 400;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            float dec;
            dec = ((long double)(7 * skill->GetLevel()) + 33.6) * 0.2;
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
            return 700;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            int Level;
            int Attack;
            PlayerWrapper *v5;
            double v6;
            float dec;
            float deca;
            dec = ((long double)(7 * skill->GetLevel()) + 33.6) * 0.8;
            Player = skill->GetPlayer();
            Player->SetDecmp(dec);
            Level = skill->GetLevel();
            v6 = (double)(7 * skill->GetLevel() * Level);
            deca = (long double)skill->GetLevel() * 174.4 + v6 + 676.4;
            skill->SetPlus(deca);
            skill->SetRatio(0.0);
            Attack = skill->GetAttack();
            skill->SetDamage(Attack);
            v5 = skill->GetPlayer();
            v5->SetPerform(1);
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
    Skill72Stub() : SkillStub(72)
    {
        cls = 0;
        name = L"忘情式";
        nativename = "忘情式";
        icon = "忘情式.dds";
        max_level = 10;
        type = 1;
        apcost = 100;
        arrowcost = 0;
        apgain = 0;
        attr = 1;
        rank = 3;
        eventflag = 0;
        time_type = 0;
        showorder = 1121;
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
        effect = "忘情式.sgc";
        pre_skills.push_back(std::pair<ID, int>(3, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill72Stub() {}
#ifdef _SKILL_SERVER
    float GetHitrate(Skill *skill) const
    {
        return (long double)skill->GetLevel() * 0.1 + 1.5;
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
        float v8;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        v8 = (float)(500 * skill->GetLevel() + 4000);
        v3 = skill->GetVictim();
        v3->SetTime(v8);
        v4 = skill->GetVictim();
        v4->SetRatio(0.5);
        v5 = skill->GetVictim();
        v5->SetShowicon(0);
        v6 = skill->GetVictim();
        v6->SetSlowpray(1);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 11800, 17300, 24600, 34200, 47000, 64000, 87000, 118000, 160000, 239000 };
        return array[skill->GetLevel() - 1];
    }
#ifdef _SKILL_SERVER
    int GetAttackspeed(Skill *skill) const
    {
        return 2;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 15000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 700;
    }
    float GetPraydistance(Skill *skill) const
    {
        PlayerWrapper *Player;
        Player = skill->GetPlayer();
        return Player->GetRange();
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 29, 34, 39, 44, 49, 54, 59, 64, 69, 74 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 15000, 22000, 32000, 45000, 62000, 85000, 120000, 160000, 210000, 320000 };
        return array[skill->GetLevel() - 1];
    }
    float GetAttackdistance(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_SERVER
    float GetEffectdistance(Skill *skill) const
    {
        return 13.3;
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
        return 300 * skill->GetLevel();
    }
#endif
    float GetGpcost(Skill *skill) const
    {
        return 0.0;
    }
    float GetMpcost(Skill *skill) const
    {
        return (long double)(7 * skill->GetLevel()) + 33.6;
    }
    float GetRadius(Skill *skill) const
    {
        return 0.0;
    }
};
}
#endif
