#ifndef __CPPGEN_GNET_SKILL1597
#define __CPPGEN_GNET_SKILL1597
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1597 : public Skill
{
public:
    enum { SKILL_ID = 1597 };
    Skill1597() : Skill(SKILL_ID) {}
};
#endif
class Skill1597Stub : public SkillStub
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
            return 867;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            float dec;
            dec = (long double)(18 * skill->GetLevel() + 60) * 0.2;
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
            return 1135;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            float dec;
            dec = (long double)(18 * skill->GetLevel() + 60) * 0.8;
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
    Skill1597Stub() : SkillStub(1597)
    {
        cls = 9;
        name = L"震怒幻影";
        nativename = "震怒幻影";
        icon = "震怒幻影.dds";
        max_level = 10;
        type = 3;
        apcost = 0;
        arrowcost = 0;
        apgain = 15;
        attr = 4;
        rank = 4;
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
        dobless = 1;
        commoncooldown = 8;
        commoncooldowntime = 30000;
        restrict_weapons.push_back(292);
        restrict_weapons.push_back(0);
        effect = "巫师_生命气泡.sgc";
        pre_skills.push_back(std::pair<ID, int>(1545, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill1597Stub() {}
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
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        v3 = skill->GetVictim();
        v3->SetValue(1.0);
        v4 = skill->GetVictim();
        v4->SetPhysichurt(1);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 6150, 8000, 10350, 13300, 17025, 21750, 27750, 35500, 45250, 66500 };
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
        return 30000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 1135;
    }
    float GetPraydistance(Skill *skill) const
    {
        return 30.0;
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 39, 44, 49, 54, 59, 64, 69, 74, 79, 84 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 8000, 10500, 13500, 17500, 22500, 30000, 37500, 47500, 60000, 90000 };
        return array[skill->GetLevel() - 1];
    }
    float GetAttackdistance(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_SERVER
    float GetEffectdistance(Skill *skill) const
    {
        return 40.0;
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
        float Level;
        Victim = skill->GetVictim();
        Victim->SetTime(60000.0);
        Level = (float)skill->GetLevel();
        v3 = skill->GetVictim();
        v3->SetRatio(Level);
        v4 = skill->GetVictim();
        v4->SetAmount(1.0);
        v5 = skill->GetVictim();
        v5->SetValue(26911.0);
        v6 = skill->GetVictim();
        v6->SetSummonplantpet(1);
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
        return (long double)(18 * skill->GetLevel() + 60);
    }
    float GetRadius(Skill *skill) const
    {
        return (long double)(skill->GetLevel() + 10);
    }
};
}
#endif
