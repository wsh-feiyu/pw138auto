#ifndef __CPPGEN_GNET_SKILL301
#define __CPPGEN_GNET_SKILL301
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill301 : public Skill
{
public:
    enum { SKILL_ID = 301 };
    Skill301() : Skill(SKILL_ID) {}
};
#endif
class Skill301Stub : public SkillStub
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
            return 1500;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            float dec;
            dec = ((long double)skill->GetLevel() * 8.1 + 22.7) * 0.2;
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
            return 800;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            int Magicattack;
            PlayerWrapper *v4;
            float dec;
            dec = ((long double)skill->GetLevel() * 8.1 + 22.7) * 0.8;
            Player = skill->GetPlayer();
            Player->SetDecmp(dec);
            skill->SetPlus(0.0);
            skill->SetRatio(0.0);
            Magicattack = skill->GetMagicattack();
            skill->SetWooddamage(Magicattack);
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
    Skill301Stub() : SkillStub(301)
    {
        cls = 3;
        name = L"炎蛊";
        nativename = "炎蛊";
        icon = "炎蛊.dds";
        max_level = 10;
        type = 1;
        apcost = 0;
        arrowcost = 0;
        cpgain = 0;
        apgain = 20;
        attr = 3;
        rank = 2;
        eventflag = 0;
        time_type = 0;
        showorder = 1603;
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
        restrict_weapons.push_back(292);
        effect = "炎蛊.sgc";
        pre_skills.push_back(std::pair<ID, int>(300, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill301Stub() {}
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
        double v8;
        double v9;
        float d;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        v3 = skill->GetVictim();
        v3->SetTime(30000.0);
        v4 = skill->GetVictim();
        v4->SetShowicon(0);
        v9 = (long double)skill->GetLevel() * 10.9;
        v8 = (long double)skill->GetLevel() * v9;
        d = (long double)skill->GetLevel() * 228.3 + v8 + 554.0;
        v5 = skill->GetVictim();
        v5->SetAmount(d);
        v6 = skill->GetVictim();
        v6->SetBurning(1);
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
        return 26;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 15000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 800;
    }
    float GetPraydistance(Skill *skill) const
    {
        return (long double)skill->GetLevel() * 0.9 + 16.5;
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
        return (long double)skill->GetLevel() * 8.1 + 22.7;
    }
    float GetRadius(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_CLIENT
        int GetIntroduction (Skill * skill, wchar_t * buffer, int length, wchar_t * format) const
        {
            return _snwprintf (buffer, length, format,
                               skill->GetLevel (),
                               16.5 + 0.9 * skill->GetLevel (),
                               22.7 + 8.1 * skill->GetLevel (), 9.1 * skill->GetLevel () * skill->GetLevel () + 236.1 * skill->GetLevel () + 656);

        }
#endif
};
}
#endif
