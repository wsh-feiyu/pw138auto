#ifndef __CPPGEN_GNET_SKILL977
#define __CPPGEN_GNET_SKILL977
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill977 : public Skill
{
public:
    enum { SKILL_ID = 977 };
    Skill977() : Skill(SKILL_ID) {}
};
#endif
class Skill977Stub : public SkillStub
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
            dec = (long double)(10 * skill->GetLevel() + 300) * 0.2;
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
            return 500;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            int Magicattack;
            PlayerWrapper *v4;
            float dec;
            float deca;
            dec = (long double)(10 * skill->GetLevel() + 300) * 0.8;
            Player = skill->GetPlayer();
            Player->SetDecmp(dec);
            skill->SetPlus(0.0);
            deca = (long double)skill->GetLevel() * 0.1;
            skill->SetRatio(deca);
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
    Skill977Stub() : SkillStub(977)
    {
        cls = 3;
        name = L"狂·虹霓咒";
        nativename = "狂·虹霓咒";
        icon = "狂-虹霓咒.dds";
        max_level = 10;
        type = 1;
        apcost = 20;
        arrowcost = 0;
        cpgain = 0;
        apgain = 0;
        attr = 3;
        rank = 32;
        eventflag = 0;
        time_type = 0;
        showorder = 2456;
        allow_land = 1;
        allow_air = 1;
        allow_water = 1;
        allow_ride = 0;
        auto_attack = 0;
        long_range = 0;
        restrict_corpse = 0;
        allow_forms = 2;
        range.type = 3;
        doenchant = 1;
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        restrict_weapons.push_back(292);
        restrict_weapons.push_back(0);
        effect = "残体咒.sgc";
        pre_skills.push_back(std::pair<ID, int>(677, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill977Stub() {}
#ifdef _SKILL_SERVER
    float GetHitrate(Skill *skill) const
    {
        return (long double)skill->GetLevel() * 0.05 + 1.5;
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
        PlayerWrapper *v12;
        PlayerWrapper *v13;
        PlayerWrapper *v14;
        PlayerWrapper *v15;
        float v17;
        float d;
        float da;
        float db;
        float dc;
        float dd;
        d = (long double)skill->GetLevel() + 30.0;
        Victim = skill->GetVictim();
        Victim->SetProbability(d);
        v17 = (float)(200 * skill->GetLevel() + 4000);
        v3 = skill->GetVictim();
        v3->SetTime(v17);
        v4 = skill->GetVictim();
        v4->SetShowicon(0);
        v5 = skill->GetVictim();
        v5->SetFix(1);
        da = (long double)(2 * skill->GetLevel()) + 42.0;
        v6 = skill->GetVictim();
        v6->SetProbability(da);
        v7 = skill->GetVictim();
        v7->SetTime(9000.0);
        db = (long double)skill->GetLevel() * 0.01 + 0.3;
        v8 = skill->GetVictim();
        v8->SetRatio(db);
        v9 = skill->GetVictim();
        v9->SetShowicon(0);
        v10 = skill->GetVictim();
        v10->SetDecattack(1);
        dc = (long double)(2 * skill->GetLevel()) + 42.0;
        v11 = skill->GetVictim();
        v11->SetProbability(dc);
        v12 = skill->GetVictim();
        v12->SetTime(9000.0);
        dd = (long double)skill->GetLevel() * 0.01 + 0.3;
        v13 = skill->GetVictim();
        v13->SetRatio(dd);
        v14 = skill->GetVictim();
        v14->SetShowicon(0);
        v15 = skill->GetVictim();
        v15->SetDecmagic(1);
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
        return 10;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 20000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 500;
    }
    float GetPraydistance(Skill *skill) const
    {
        return (long double)skill->GetLevel() * 0.4 + 12.0;
    }
    int GetRequiredItem(Skill *skill) const
    {
        static const int array[10] = { 20433, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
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
        return (long double)skill->GetLevel() * 0.5 + 20.0;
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
        return 200;
    }
#endif
    float GetGpcost(Skill *skill) const
    {
        return 0.0;
    }
    float GetMpcost(Skill *skill) const
    {
        return (long double)(10 * skill->GetLevel() + 300);
    }
    float GetRadius(Skill *skill) const
    {
        return (long double)skill->GetLevel() * 0.4 + 12.0;
    }
#ifdef _SKILL_CLIENT
        int GetIntroduction (Skill * skill, wchar_t * buffer, int length, wchar_t * format) const
        {
            return _snwprintf (buffer, length, format, skill->GetLevel (), 5 + skill->GetLevel () * 0.5);

        }
#endif
};
}
#endif
