#ifndef __CPPGEN_GNET_SKILL116
#define __CPPGEN_GNET_SKILL116
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill116 : public Skill
{
public:
    enum { SKILL_ID = 116 };
    Skill116() : Skill(SKILL_ID) {}
};
#endif
class Skill116Stub : public SkillStub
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
            return 2500;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            float dec;
            dec = (long double)(30 * skill->GetLevel() + 340) * 0.2;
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
            return 1000;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            float dec;
            dec = (long double)(30 * skill->GetLevel() + 340) * 0.8;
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
    Skill116Stub() : SkillStub(116)
    {
        cls = 7;
        name = L"海纳百川";
        nativename = "海纳百川";
        icon = "海纳百川.dds";
        max_level = 10;
        type = 2;
        apcost = 0;
        arrowcost = 0;
        apgain = 15;
        attr = 0;
        rank = 5;
        eventflag = 0;
        time_type = 0;
        showorder = 1407;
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
        effect = "海纳百川.sgc";
        pre_skills.push_back(std::pair<ID, int>(15, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill116Stub() {}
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
        int Magicdamage;
        int v4;
        PlayerWrapper *v5;
        PlayerWrapper *v6;
        PlayerWrapper *v7;
        PlayerWrapper *v8;
        PlayerWrapper *v9;
        int v10;
        int v11;
        PlayerWrapper *v12;
        PlayerWrapper *v13;
        float v15;
        float v16;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        Magicdamage = skill->GetMagicdamage();
        v4 = (skill->GetLevel() + 5) * Magicdamage / 10;
        v15 = (float)(60 * skill->GetLevel() + v4 + 630);
        v5 = skill->GetVictim();
        v5->SetValue(v15);
        v6 = skill->GetVictim();
        v6->SetHeal(1);
        v7 = skill->GetVictim();
        v7->SetProbability(100.0);
        v8 = skill->GetVictim();
        v8->SetTime(15000.0);
        v9 = skill->GetVictim();
        v9->SetShowicon(0);
        v10 = skill->GetMagicdamage();
        v11 = (skill->GetLevel() + 5) * v10 / 10;
        v16 = (float)(60 * skill->GetLevel() + v11 + 630);
        v12 = skill->GetVictim();
        v12->SetValue(v16);
        v13 = skill->GetVictim();
        v13->SetHpgen(1.0);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 37600, 48160, 61520, 78640, 100000, 128000, 172000, 261600, 387200, 564000 };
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
        return 1000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 1000;
    }
    float GetPraydistance(Skill *skill) const
    {
        return (long double)skill->GetLevel() * 0.9 + 17.5;
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 49, 53, 57, 61, 65, 69, 73, 77, 81, 85 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 49600, 64000, 80000, 104000, 136000, 168000, 232000, 352000, 520000, 760000 };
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
        return (long double)(30 * skill->GetLevel() + 340);
    }
    float GetRadius(Skill *skill) const
    {
        return (long double)skill->GetLevel() * 0.5 + 10.0;
    }
#ifdef _SKILL_CLIENT
    int GetIntroduction (Skill * skill, wchar_t * buffer, int length, wchar_t * format) const
        {
            return _snwprintf (buffer, length, format,
                               skill->GetLevel (),
                               17.5 + 0.9 * skill->GetLevel (),
                               450 + 40 * skill->GetLevel (),
                               630 + 60 * skill->GetLevel (), 20 + 3 * skill->GetLevel (), 630 + 60 * skill->GetLevel ());

        }
#endif
};
}
#endif
