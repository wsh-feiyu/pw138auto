#ifndef __CPPGEN_GNET_SKILL379
#define __CPPGEN_GNET_SKILL379
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill379 : public Skill
{
public:
    enum { SKILL_ID = 379 };
    Skill379() : Skill(SKILL_ID) {}
};
#endif
class Skill379Stub : public SkillStub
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
            Player = skill->GetPlayer();
            Player->SetDecmp(25.0);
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
            return 1000;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            int Attack;
            PlayerWrapper *v4;
            Player = skill->GetPlayer();
            Player->SetDecmp(100.0);
            skill->SetPlus(2856.0);
            skill->SetRatio(0.0);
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
    Skill379Stub() : SkillStub(379)
    {
        cls = 0;
        name = L"狂·流水";
        nativename = "狂·流水";
        icon = "流水2.dds";
        max_level = 1;
        type = 1;
        apcost = 30;
        arrowcost = 0;
        apgain = 0;
        attr = 1;
        rank = 30;
        eventflag = 0;
        is_senior = 1;
        time_type = 0;
        showorder = 1103;
        allow_land = 1;
        allow_air = 1;
        allow_water = 1;
        allow_ride = 0;
        auto_attack = 1;
        long_range = 0;
        restrict_corpse = 0;
        allow_forms = 1;
        range.type = 0;
        doenchant = 0;
        dobless = 1;
        commoncooldown = 0;
        commoncooldowntime = 0;
        restrict_weapons.push_back(0);
        restrict_weapons.push_back(1);
        restrict_weapons.push_back(182);
        restrict_weapons.push_back(5);
        restrict_weapons.push_back(292);
        restrict_weapons.push_back(9);
        effect = "2流水.sgc";
        pre_skills.push_back(std::pair<ID, int>(54, 10));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill379Stub() {}
#ifdef _SKILL_SERVER
    float GetHitrate(Skill *skill) const
    {
        return 3.0;
    }
#endif
#ifdef _SKILL_SERVER
    bool TakeEffect(Skill *skill) const
    {
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 1000000, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
#ifdef _SKILL_SERVER
    int GetAttackspeed(Skill *skill) const
    {
        return 12;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 3000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 1000;
    }
    float GetPraydistance(Skill *skill) const
    {
        PlayerWrapper *Player;
        Player = skill->GetPlayer();
        return Player->GetRange();
    }
    int GetRequiredItem(Skill *skill) const
    {
        static const int array[10] = { 9448, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 89, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 1000000, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
    float GetAttackdistance(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_SERVER
    float GetEffectdistance(Skill *skill) const
    {
        return 14.1;
    }
#endif
#ifdef _SKILL_SERVER
    bool BlessMe(Skill *skill) const
    {
        PlayerWrapper *Victim;
        PlayerWrapper *v3;
        PlayerWrapper *v4;
        Victim = skill->GetVictim();
        Victim->SetProbability(25.0);
        v3 = skill->GetVictim();
        v3->SetValue(800.0);
        v4 = skill->GetVictim();
        v4->SetHeal(1);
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
        return 3000;
    }
#endif
    float GetGpcost(Skill *skill) const
    {
        return 0.0;
    }
    float GetMpcost(Skill *skill) const
    {
        return 125.0;
    }
    float GetRadius(Skill *skill) const
    {
        return 0.0;
    }
};
}
#endif
