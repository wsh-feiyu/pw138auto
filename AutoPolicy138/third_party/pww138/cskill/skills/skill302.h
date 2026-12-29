#ifndef __CPPGEN_GNET_SKILL302
#define __CPPGEN_GNET_SKILL302
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill302 : public Skill
{
public:
    enum { SKILL_ID = 302 };
    Skill302() : Skill(SKILL_ID) {}
};
#endif
class Skill302Stub : public SkillStub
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
            dec = ((long double)skill->GetLevel() * 10.8 + 51.8) * 0.2;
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
            double v5;
            double v6;
            float dec;
            float deca;
            float decb;
            dec = ((long double)skill->GetLevel() * 10.8 + 51.8) * 0.8;
            Player = skill->GetPlayer();
            Player->SetDecmp(dec);
            v6 = (long double)skill->GetLevel() * 7.4;
            v5 = (long double)skill->GetLevel() * v6;
            deca = (long double)skill->GetLevel() * 184.2 + v5 + 714.1;
            skill->SetPlus(deca);
            decb = (long double)skill->GetLevel() * 0.05 + 0.5;
            skill->SetRatio(decb);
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
    Skill302Stub() : SkillStub(302)
    {
        cls = 3;
        name = L"凌霜蛊";
        nativename = "凌霜蛊";
        icon = "凌霜蛊.dds";
        max_level = 10;
        type = 1;
        apcost = 100;
        arrowcost = 0;
        apgain = 0;
        cpgain = 10;
        attr = 3;
        rank = 3;
        eventflag = 0;
        time_type = 0;
        showorder = 1605;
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
        effect = "凌霜蛊.sgc";
        pre_skills.push_back(std::pair<ID, int>(301, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill302Stub() {}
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
        double v13;
        double v14;
        float d;
        float da;
        d = (long double)(5 * skill->GetLevel()) + 30.0;
        Victim = skill->GetVictim();
        Victim->SetProbability(d);
        v3 = skill->GetVictim();
        v3->SetTime(9000.0);
        v4 = skill->GetVictim();
        v4->SetShowicon(0);
        v14 = (long double)skill->GetLevel() * 7.4;
        v13 = (long double)skill->GetLevel() * v14;
        da = (long double)skill->GetLevel() * 184.2 + v13 + 714.1;
        v5 = skill->GetVictim();
        v5->SetAmount(da);
        v6 = skill->GetVictim();
        v6->SetFlood(1);
        v7 = skill->GetVictim();
        v7->SetProbability(-1.0);
        v8 = skill->GetVictim();
        v8->SetTime(9000.0);
        v9 = skill->GetVictim();
        v9->SetRatio(0.40000001);
        v10 = skill->GetVictim();
        v10->SetShowicon(0);
        v11 = skill->GetVictim();
        v11->SetSlow(1);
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
        return (long double)skill->GetLevel() * 10.8 + 51.8;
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
                               51.8 + 10.8 * skill->GetLevel (),
                               50 + 5 * skill->GetLevel (),
                               5.7 * skill->GetLevel () * skill->GetLevel () + 191 * skill->GetLevel () + 816.1,
                               30 + 5 * skill->GetLevel (), 5.7 * skill->GetLevel () * skill->GetLevel () + 191 * skill->GetLevel () + 816.1);

        }
#endif
};
}
#endif
