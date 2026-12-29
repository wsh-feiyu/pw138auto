#ifndef __CPPGEN_GNET_SKILL987
#define __CPPGEN_GNET_SKILL987
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill987 : public Skill
{
public:
    enum { SKILL_ID = 987 };
    Skill987() : Skill(SKILL_ID) {}
};
#endif
class Skill987Stub : public SkillStub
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
            return 1000;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            float dec;
            dec = (long double)(5 * skill->GetLevel() + 260) * 0.2;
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
            int v3;
            int Level;
            int Attack;
            PlayerWrapper *v6;
            float v7;
            float dec;
            float deca;
            dec = (long double)(5 * skill->GetLevel() + 260) * 0.8;
            Player = skill->GetPlayer();
            Player->SetDecmp(dec);
            v3 = 123 * skill->GetLevel();
            Level = skill->GetLevel();
            v7 = (float)(2 * (Level * skill->GetLevel() + v3) + 5800);
            skill->SetPlus(v7);
            deca = (long double)skill->GetLevel() * 0.1;
            skill->SetRatio(deca);
            Attack = skill->GetAttack();
            skill->SetDamage(Attack);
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
    Skill987Stub() : SkillStub(987)
    {
        cls = 6;
        name = L"真·羽魂嗜";
        nativename = "真·羽魂嗜";
        icon = "真-羽魂嗜.dds";
        max_level = 10;
        type = 1;
        apcost = 20;
        arrowcost = 1;
        apgain = 0;
        attr = 1;
        rank = 22;
        eventflag = 0;
        time_type = 0;
        showorder = 2556;
        allow_land = 1;
        allow_air = 1;
        allow_water = 1;
        allow_ride = 0;
        auto_attack = 1;
        long_range = 1;
        restrict_corpse = 0;
        allow_forms = 1;
        range.type = 0;
        doenchant = 1;
        dobless = 1;
        commoncooldown = 0;
        commoncooldowntime = 0;
        restrict_weapons.push_back(13);
        effect = "击退矢.sgc";
        pre_skills.push_back(std::pair<ID, int>(620, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill987Stub() {}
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
        float d;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        v8 = (float)(500 * skill->GetLevel() + 10000);
        v3 = skill->GetVictim();
        v3->SetTime(v8);
        d = (long double)skill->GetLevel() * 0.01 + 0.1;
        v4 = skill->GetVictim();
        v4->SetRatio(d);
        v5 = skill->GetVictim();
        v5->SetShowicon(0);
        v6 = skill->GetVictim();
        v6->SetSlowpray(1);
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
        return 20;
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
        PlayerWrapper *Player;
        Player = skill->GetPlayer();
        return Player->GetRange();
    }
    int GetRequiredItem(Skill *skill) const
    {
        static const int array[10] = { 20420, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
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
        PlayerWrapper *Player;
        Player = skill->GetPlayer();
        return Player->GetRange() + 5.0;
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
        Victim = skill->GetVictim();
        Victim->SetProbability(35.0);
        v8 = (float)(500 * skill->GetLevel() + 5000);
        v3 = skill->GetVictim();
        v3->SetTime(v8);
        d = (long double)skill->GetLevel() * 0.01 + 0.1;
        v4 = skill->GetVictim();
        v4->SetRatio(d);
        v5 = skill->GetVictim();
        v5->SetShowicon(0);
        v6 = skill->GetVictim();
        v6->SetFastattack(1);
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
        return (long double)(5 * skill->GetLevel() + 260);
    }
    float GetRadius(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_CLIENT
    int GetIntroduction (Skill * skill, wchar_t * buffer, int length, wchar_t * format) const
        {
            return _snwprintf (buffer, length, format,
                               skill->GetLevel (), 15 + (skill->GetLevel () - 1) * 2, 200 + skill->GetLevel () * 8, 5 + skill->GetLevel ());

        }
#endif
};
}
#endif
