#ifndef __CPPGEN_GNET_SKILL1576
#define __CPPGEN_GNET_SKILL1576
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1576 : public Skill
{
public:
    enum { SKILL_ID = 1576 };
    Skill1576() : Skill(SKILL_ID) {}
};
#endif
class Skill1576Stub : public SkillStub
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
            return 2067;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            float dec;
            dec = (long double)(12 * skill->GetLevel() + 6) * 0.2;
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
            return 868;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            float dec;
            dec = (long double)(12 * skill->GetLevel() + 6) * 0.8;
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
    Skill1576Stub() : SkillStub(1576)
    {
        cls = 9;
        name = L"长生诀";
        nativename = "长生诀";
        icon = "长生诀.dds";
        max_level = 10;
        type = 2;
        apcost = 0;
        arrowcost = 0;
        apgain = 10;
        attr = 4;
        rank = 1;
        eventflag = 0;
        time_type = 0;
        showorder = 1807;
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
        effect = "灵炎_长生诀.sgc";
        pre_skills.push_back(std::pair<ID, int>(1575, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill1576Stub() {}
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
        PlayerWrapper *Player;
        PlayerWrapper *v11;
        PlayerWrapper *v12;
        double v14;
        float d;
        float da;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        v3 = skill->GetVictim();
        v3->SetTime(60000.0);
        d = (long double)skill->GetLevel() * 0.01 + 0.1;
        v4 = skill->GetVictim();
        v4->SetRatio(d);
        v5 = skill->GetVictim();
        v5->SetValue(0.0);
        v6 = skill->GetVictim();
        v6->SetInchp3(1);
        v7 = skill->GetVictim();
        v7->SetProbability(100.0);
        v8 = skill->GetVictim();
        v8->SetTime(60000.0);
        v9 = skill->GetVictim();
        v9->SetShowicon(0);
        v14 = (long double)skill->GetLevel() * 0.002;
        Player = skill->GetPlayer();
        da = (long double)Player->GetMaxhp() * v14;
        v11 = skill->GetVictim();
        v11->SetValue(da);
        v12 = skill->GetVictim();
        v12->SetFasthpgen(1);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 1000, 2400, 4600, 7700, 11800, 17300, 24600, 34200, 47000, 64000 };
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
        return 5000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 868;
    }
    float GetPraydistance(Skill *skill) const
    {
        PlayerWrapper *Player;
        Player = skill->GetPlayer();
        return Player->GetPrayrangeplus() + 20.0;
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 9, 14, 19, 24, 29, 34, 39, 44, 49, 54 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 1000, 2800, 5600, 9500, 15000, 22000, 32000, 45000, 62000, 85000 };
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
        return Player->GetPrayrangeplus() + 30.0;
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
        return (long double)(12 * skill->GetLevel() + 6);
    }
    float GetRadius(Skill *skill) const
    {
        return (long double)(skill->GetLevel() + 10);
    }
};
}
#endif
