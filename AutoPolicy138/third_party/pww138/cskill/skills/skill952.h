#ifndef __CPPGEN_GNET_SKILL952
#define __CPPGEN_GNET_SKILL952
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill952 : public Skill
{
public:
    enum { SKILL_ID = 952 };
    Skill952() : Skill(SKILL_ID) {}
};
#endif
class Skill952Stub : public SkillStub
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
            return 200;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            float dec;
            dec = (long double)(3 * skill->GetLevel() + 150) * 0.2;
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
            return 800;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            int Attack;
            PlayerWrapper *v4;
            float v5;
            float dec;
            float deca;
            dec = (long double)(3 * skill->GetLevel() + 150) * 0.8;
            Player = skill->GetPlayer();
            Player->SetDecmp(dec);
            v5 = (float)(150 * skill->GetLevel() + 2852);
            skill->SetPlus(v5);
            deca = (long double)skill->GetLevel() * 0.05;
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
    Skill952Stub() : SkillStub(952)
    {
        cls = 4;
        name = L"真·灵天震";
        nativename = "真·灵天震";
        icon = "真-灵天震.dds";
        max_level = 10;
        type = 1;
        apcost = 20;
        arrowcost = 0;
        cpgain = 0;
        apgain = 0;
        attr = 1;
        rank = 22;
        eventflag = 0;
        time_type = 0;
        showorder = 2355;
        allow_land = 1;
        allow_air = 1;
        allow_water = 1;
        allow_ride = 0;
        auto_attack = 1;
        long_range = 0;
        restrict_corpse = 0;
        allow_forms = 2;
        range.type = 0;
        doenchant = 1;
        dobless = 1;
        commoncooldown = 0;
        commoncooldowntime = 0;
        restrict_weapons.push_back(9);
        effect = "绞杀.sgc";
        pre_skills.push_back(std::pair<ID, int>(528, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill952Stub() {}
#ifdef _SKILL_SERVER
    float GetHitrate(Skill *skill) const
    {
        return (long double)skill->GetLevel() * 0.1 + 2.0;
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
        float d;
        d = (long double)(3 * skill->GetLevel()) + 70.0;
        Victim = skill->GetVictim();
        Victim->SetProbability(d);
        v3 = skill->GetVictim();
        v3->SetTime(4000.0);
        v4 = skill->GetVictim();
        v4->SetDizzy2(1);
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
        return 35000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 800;
    }
    float GetPraydistance(Skill *skill) const
    {
        return (long double)skill->GetLevel() * 0.5 + 15.0;
    }
    int GetRequiredItem(Skill *skill) const
    {
        static const int array[10] = { 20425, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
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
        return 30.0;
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
        d = (long double)(2 * skill->GetLevel()) + 30.0;
        Victim = skill->GetVictim();
        Victim->SetProbability(d);
        v3 = skill->GetVictim();
        v3->SetTime(6000.0);
        v4 = skill->GetVictim();
        v4->SetShowicon(0);
        v8 = (float)(skill->GetLevel() + 10);
        v5 = skill->GetVictim();
        v5->SetValue(v8);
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
        return 200;
    }
#endif
    float GetGpcost(Skill *skill) const
    {
        return 0.0;
    }
    float GetMpcost(Skill *skill) const
    {
        return (long double)(3 * skill->GetLevel() + 150);
    }
    float GetRadius(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_CLIENT
        int GetIntroduction (Skill * skill, wchar_t * buffer, int length, wchar_t * format) const
        {
            return _snwprintf (buffer, length, format);
        }
#endif
    int GetRequiredRealmLevel(Skill * skill) const
    {
static int array[10] = { 0 };
            return array[skill->GetLevel () - 1];
    }
};
}
#endif
