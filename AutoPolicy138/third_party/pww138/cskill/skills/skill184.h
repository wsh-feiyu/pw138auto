#ifndef __CPPGEN_GNET_SKILL184
#define __CPPGEN_GNET_SKILL184
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill184 : public Skill
{
public:
    enum { SKILL_ID = 184 };
    Skill184() : Skill(SKILL_ID) {}
};
#endif
class Skill184Stub : public SkillStub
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
            dec = (long double)(12 * skill->GetLevel() + 135) * 0.2;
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
            PlayerWrapper *v3;
            float dec;
            dec = (long double)(12 * skill->GetLevel() + 135) * 0.8;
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
    Skill184Stub() : SkillStub(184)
    {
        cls = 1;
        name = L"石破天惊";
        nativename = "石破天惊";
        icon = "石破天惊.dds";
        max_level = 10;
        type = 3;
        apcost = 0;
        arrowcost = 0;
        apgain = 10;
        attr = 0;
        rank = 5;
        eventflag = 0;
        time_type = 0;
        showorder = 1223;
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
        restrict_weapons.push_back(292);
        restrict_weapons.push_back(0);
        effect = "石破天惊.sgc";
        pre_skills.push_back(std::pair<ID, int>(98, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill184Stub() {}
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
        float v9;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        v9 = (float)(300 * skill->GetLevel() + 3000);
        v3 = skill->GetVictim();
        v3->SetTime(v9);
        v4 = skill->GetVictim();
        v4->SetShowicon(0);
        v5 = skill->GetVictim();
        v5->SetSealed(1);
        v6 = skill->GetVictim();
        v6->SetProbability(100.0);
        v7 = skill->GetVictim();
        v7->SetBreak(1);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 47000, 60200, 76900, 98300, 125000, 160000, 215000, 327000, 484000, 705000 };
        return array[skill->GetLevel() - 1];
    }
#ifdef _SKILL_SERVER
    int GetAttackspeed(Skill *skill) const
    {
        return 27;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 31000 - 1000 * skill->GetLevel();
    }
    int GetExecutetime(Skill *skill) const
    {
        return 2000;
    }
    float GetPraydistance(Skill *skill) const
    {
        return (long double)skill->GetLevel() * 0.9 + 19.5;
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 49, 53, 57, 61, 65, 69, 73, 77, 81, 85 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 62000, 80000, 100000, 130000, 170000, 210000, 290000, 440000, 650000, 950000 };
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
        return 100;
    }
#endif
    float GetGpcost(Skill *skill) const
    {
        return 0.0;
    }
    float GetMpcost(Skill *skill) const
    {
        return (long double)(12 * skill->GetLevel() + 135);
    }
    float GetRadius(Skill *skill) const
    {
        return 0.0;
    }
};
}
#endif
