#ifndef __CPPGEN_GNET_SKILL130
#define __CPPGEN_GNET_SKILL130
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill130 : public Skill
{
public:
    enum { SKILL_ID = 130 };
    Skill130() : Skill(SKILL_ID) {}
};
#endif
class Skill130Stub : public SkillStub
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
            return 4000;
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
            return 1500;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            int Level;
            int Magicattack;
            PlayerWrapper *v5;
            double v6;
            float dec;
            float deca;
            float decb;
            dec = (long double)(18 * skill->GetLevel() + 336) * 0.8;
            Player = skill->GetPlayer();
            Player->SetDecmp(dec);
            Level = skill->GetLevel();
            v6 = (double)(6 * skill->GetLevel() * Level);
            deca = (long double)skill->GetLevel() * 377.7 + v6 + 4960.1;
            skill->SetPlus(deca);
            decb = (long double)skill->GetLevel() * 0.2 + 2.0;
            skill->SetRatio(decb);
            Magicattack = skill->GetMagicattack();
            skill->SetGolddamage(Magicattack);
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
    Skill130Stub() : SkillStub(130)
    {
        cls = 7;
        name = L"狂雷天威";
        nativename = "狂雷天威";
        icon = "狂雷天威.dds";
        max_level = 10;
        type = 1;
        apcost = 200;
        arrowcost = 0;
        apgain = 0;
        attr = 2;
        rank = 6;
        eventflag = 0;
        time_type = 0;
        showorder = 1429;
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
        restrict_weapons.push_back(292);
        restrict_weapons.push_back(0);
        effect = "狂雷天威.sgc";
        pre_skills.push_back(std::pair<ID, int>(163, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill130Stub() {}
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
        float v8;
        float d;
        d = (long double)skill->GetLevel() + 85.0;
        Victim = skill->GetVictim();
        Victim->SetProbability(d);
        v8 = (float)(200 * skill->GetLevel() + 6000);
        v3 = skill->GetVictim();
        v3->SetTime(v8);
        v4 = skill->GetVictim();
        v4->SetRatio(0.60000002);
        v5 = skill->GetVictim();
        v5->SetShowicon(0);
        v6 = skill->GetVictim();
        v6->SetSlow(1);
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
        return 6;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 30000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 1500;
    }
    float GetPraydistance(Skill *skill) const
    {
        return (long double)skill->GetLevel() * 0.9 + 17.5;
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
        return (long double)skill->GetLevel() * 0.3 + 4.0;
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
#ifdef _SKILL_CLIENT
    int GetIntroduction (Skill * skill, wchar_t * buffer, int length, wchar_t * format) const
        {
            return _snwprintf (buffer, length, format,
                               skill->GetLevel (),
                               17.5 + 0.9 * skill->GetLevel (),
                               336 + 18 * skill->GetLevel (),
                               8 + 0.4 * skill->GetLevel (),
                               200 + 20 * skill->GetLevel (),
                               6 * skill->GetLevel () * skill->GetLevel () + 377.7 * skill->GetLevel () + 4960.1,
                               85 + skill->GetLevel (), 6 + 0.2 * skill->GetLevel ());

        }
#endif
};
}
#endif
