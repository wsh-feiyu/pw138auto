#ifndef __CPPGEN_GNET_SKILL1151
#define __CPPGEN_GNET_SKILL1151
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1151 : public Skill
{
public:
    enum { SKILL_ID = 1151 };
    Skill1151() : Skill(SKILL_ID) {}
};
#endif
class Skill1151Stub : public SkillStub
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
            return 2300;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            float dec;
            dec = (long double)(40 * skill->GetLevel() + 275) * 0.2;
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
            return 1200;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            float dec;
            dec = (long double)(40 * skill->GetLevel() + 275) * 0.8;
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
    Skill1151Stub() : SkillStub(1151)
    {
        cls = 2;
        name = L"清风夜露";
        nativename = "清风夜露";
        icon = "清风夜露.dds";
        max_level = 10;
        type = 2;
        apcost = 0;
        arrowcost = 0;
        apgain = 20;
        attr = 4;
        rank = 4;
        eventflag = 0;
        time_type = 0;
        showorder = 1821;
        allow_land = 1;
        allow_air = 1;
        allow_water = 1;
        allow_ride = 0;
        auto_attack = 0;
        long_range = 0;
        restrict_corpse = 0;
        allow_forms = 1;
        range.type = 2;
        doenchant = 1;
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        restrict_weapons.push_back(21527);
        effect = "清心咒.sgc";
        pre_skills.push_back(std::pair<ID, int>(1145, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill1151Stub() {}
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
        int Level;
        PlayerWrapper *v4;
        PlayerWrapper *v5;
        double v7;
        double v8;
        double Magicdamage;
        float d;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        Magicdamage = (double)skill->GetMagicdamage();
        v8 = ((long double)skill->GetLevel() * 0.02 + 0.3) * Magicdamage;
        Level = skill->GetLevel();
        v7 = (long double)(4 * Level * skill->GetLevel()) + v8;
        d = (long double)(63 * skill->GetLevel()) + v7 + 587.0;
        v4 = skill->GetVictim();
        v4->SetValue(d);
        v5 = skill->GetVictim();
        v5->SetHeal(1);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 24600, 32000, 41400, 53200, 68100, 87000, 111000, 142000, 181000, 266000 };
        return array[skill->GetLevel() - 1];
    }
#ifdef _SKILL_SERVER
    int GetAttackspeed(Skill *skill) const
    {
        return 3;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 10000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 1200;
    }
    float GetPraydistance(Skill *skill) const
    {
        return (long double)skill->GetLevel() * 0.9 + 19.5;
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 39, 43, 47, 51, 55, 59, 63, 67, 71, 75 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 32000, 42000, 54000, 70000, 90000, 120000, 150000, 190000, 240000, 360000 };
        return array[skill->GetLevel() - 1];
    }
    float GetAttackdistance(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_SERVER
    float GetEffectdistance(Skill *skill) const
    {
        return (long double)skill->GetLevel() * 0.9 + 25.0;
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
        return (long double)(40 * skill->GetLevel() + 275);
    }
    float GetRadius(Skill *skill) const
    {
        return (long double)(skill->GetLevel() + 20);
    }
};
}
#endif
