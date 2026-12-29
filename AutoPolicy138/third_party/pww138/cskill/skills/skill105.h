#ifndef __CPPGEN_GNET_SKILL105
#define __CPPGEN_GNET_SKILL105
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill105 : public Skill
{
public:
    enum { SKILL_ID = 105 };
    Skill105() : Skill(SKILL_ID) {}
};
#endif
class Skill105Stub : public SkillStub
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
            return 500;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            float dec;
            dec = ((long double)skill->GetLevel() * 5.5 + 26.4) * 0.2;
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
            return 2000;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            int Attack;
            PlayerWrapper *v4;
            float dec;
            float deca;
            dec = ((long double)skill->GetLevel() * 5.5 + 26.4) * 0.8;
            Player = skill->GetPlayer();
            Player->SetDecmp(dec);
            skill->SetPlus(0.0);
            deca = (long double)skill->GetLevel() * 0.1 + 1.0;
            skill->SetRatio(deca);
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
    Skill105Stub() : SkillStub(105)
    {
        cls = 4;
        name = L"风火轮";
        nativename = "风火轮";
        icon = "风火轮.dds";
        max_level = 10;
        type = 1;
        apcost = 100;
        arrowcost = 0;
        cpgain = 0;
        apgain = 0;
        attr = 1;
        rank = 3;
        eventflag = 0;
        time_type = 0;
        showorder = 1506;
        allow_land = 1;
        allow_air = 1;
        allow_water = 1;
        allow_ride = 0;
        auto_attack = 0;
        long_range = 0;
        restrict_corpse = 0;
        allow_forms = 1;
        range.type = 1;
        doenchant = 1;
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        restrict_weapons.push_back(9);
        effect = "风火轮.sgc";
        pre_skills.push_back(std::pair<ID, int>(12, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill105Stub() {}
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
        double v8;
        double v9;
        float d;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        v3 = skill->GetVictim();
        v3->SetTime(15000.0);
        v4 = skill->GetVictim();
        v4->SetShowicon(0);
        v9 = (long double)skill->GetLevel() * 6.2;
        v8 = (long double)skill->GetLevel() * v9;
        d = (long double)skill->GetLevel() * 155.5 + v8 + 603.0;
        v5 = skill->GetVictim();
        v5->SetAmount(d);
        v6 = skill->GetVictim();
        v6->SetBurning(1);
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
        return 15;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 15000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 2000;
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
        return (long double)skill->GetLevel() * 0.4 + 8.0;
    }
#ifdef _SKILL_SERVER
    float GetEffectdistance(Skill *skill) const
    {
        return 8.0;
    }
#endif
    float GetAngle(Skill *skill) const
    {
        return 1.0 - ((long double)skill->GetLevel() * 2.5 + 20.0) * 0.0111111;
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
        return (long double)skill->GetLevel() * 5.5 + 26.4;
    }
    float GetRadius(Skill *skill) const
    {
        return 3.5;
    }
#ifdef _SKILL_CLIENT
        int GetIntroduction (Skill * skill, wchar_t * buffer, int length, wchar_t * format) const
        {
            return _snwprintf (buffer, length, format,
                               skill->GetLevel (),
                               26.4 + 5.5 * skill->GetLevel (),
                               8 + 0.4 * skill->GetLevel (),
                               100 + 10 * skill->GetLevel (), 4.4 * skill->GetLevel () * skill->GetLevel () + 161.3 * skill->GetLevel () + 725);

        }
#endif
};
}
#endif
