#ifndef __CPPGEN_GNET_SKILL993
#define __CPPGEN_GNET_SKILL993
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill993 : public Skill
{
public:
    enum { SKILL_ID = 993 };
    Skill993() : Skill(SKILL_ID) {}
};
#endif
class Skill993Stub : public SkillStub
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
            dec = (long double)(5 * skill->GetLevel() + 620) * 0.2;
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
            return 1200;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            int v3;
            int Level;
            int Magicattack;
            PlayerWrapper *v6;
            float v7;
            float dec;
            float deca;
            dec = (long double)(5 * skill->GetLevel() + 620) * 0.8;
            Player = skill->GetPlayer();
            Player->SetDecmp(dec);
            v3 = 147 * skill->GetLevel();
            Level = skill->GetLevel();
            v7 = (float)(3 * skill->GetLevel() * Level + v3 + 5892);
            skill->SetPlus(v7);
            deca = (long double)skill->GetLevel() * 0.02 + 2.0;
            skill->SetRatio(deca);
            Magicattack = skill->GetMagicattack();
            skill->SetGolddamage(Magicattack);
            v6 = skill->GetPlayer();
            v6->SetPerform(1);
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
    Skill993Stub() : SkillStub(993)
    {
        cls = 7;
        name = L"狂·神威天狱";
        nativename = "狂·神威天狱";
        icon = "狂-神威天狱.dds";
        max_level = 10;
        type = 1;
        apcost = 20;
        arrowcost = 0;
        apgain = 0;
        attr = 2;
        rank = 32;
        eventflag = 0;
        time_type = 0;
        showorder = 2655;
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
        dobless = 1;
        commoncooldown = 0;
        commoncooldowntime = 0;
        restrict_weapons.push_back(0);
        restrict_weapons.push_back(292);
        effect = "疾风霹雳.sgc";
        pre_skills.push_back(std::pair<ID, int>(587, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill993Stub() {}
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
        float v13;
        float v14;
        float v15;
        float d;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        v13 = (float)(25000 - 1000 * skill->GetLevel());
        v3 = skill->GetVictim();
        v3->SetTime(v13);
        v4 = skill->GetVictim();
        v4->SetShowicon(0);
        v14 = (float)(300 * skill->GetLevel() + 2800);
        v5 = skill->GetVictim();
        v5->SetAmount(v14);
        v6 = skill->GetVictim();
        v6->SetThunder(1);
        v7 = skill->GetVictim();
        v7->SetProbability(100.0);
        v15 = (float)(500 * skill->GetLevel() + 10000);
        v8 = skill->GetVictim();
        v8->SetTime(v15);
        d = (long double)skill->GetLevel() * 0.02 + 0.15;
        v9 = skill->GetVictim();
        v9->SetRatio(d);
        v10 = skill->GetVictim();
        v10->SetShowicon(0);
        v11 = skill->GetVictim();
        v11->SetReducegold(1);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 8500000, 21753352, 24679536, 29521614, 35100720, 39781344, 49856384, 56468882, 67438493, 80060646 };
        return array[skill->GetLevel() - 1];
    }
#ifdef _SKILL_SERVER
    int GetAttackspeed(Skill *skill) const
    {
        return 28;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 30000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 1200;
    }
    float GetPraydistance(Skill *skill) const
    {
        return (long double)skill->GetLevel() + 18.5;
    }
    int GetRequiredItem(Skill *skill) const
    {
        static const int array[10] = { 20412, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 100, 102, 104, 106, 108, 110, 112, 114, 116, 118 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 8500000, 21753352, 24679536, 29521614, 35100720, 39781344, 49856384, 56468882, 67438493, 80060646 };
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
#ifdef _SKILL_SERVER
    bool BlessMe(Skill *skill) const
    {
        PlayerWrapper *Victim;
        PlayerWrapper *v3;
        PlayerWrapper *v4;
        PlayerWrapper *v5;
        PlayerWrapper *v6;
        float v8;
        float d;
        d = (long double)skill->GetLevel() + 10.0;
        Victim = skill->GetVictim();
        Victim->SetProbability(d);
        v8 = (float)(400 * skill->GetLevel() + 6000);
        v3 = skill->GetVictim();
        v3->SetTime(v8);
        v4 = skill->GetVictim();
        v4->SetShowicon(0);
        v5 = skill->GetVictim();
        v5->SetValue(15.0);
        v6 = skill->GetVictim();
        v6->SetIncsmite(1);
        return 1;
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
        return (long double)(5 * skill->GetLevel() + 620);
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
                               35 + (skill->GetLevel () - 1) * 3,
                               53 + 40 * (skill->GetLevel () - 1), (7 + 14 * (skill->GetLevel () - 1)) * 6.7, skill->GetLevel () * 3);

        }
#endif
};
}
#endif
