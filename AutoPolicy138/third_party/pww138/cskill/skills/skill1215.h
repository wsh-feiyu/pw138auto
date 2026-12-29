#ifndef __CPPGEN_GNET_SKILL1215
#define __CPPGEN_GNET_SKILL1215
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1215 : public Skill
{
public:
    enum { SKILL_ID = 1215 };
    Skill1215() : Skill(SKILL_ID) {}
};
#endif
class Skill1215Stub : public SkillStub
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
            return 300;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            Player = skill->GetPlayer();
            Player->SetDecmp(50.0);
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
            return 1900;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            int Attack;
            PlayerWrapper *v4;
            Player = skill->GetPlayer();
            Player->SetDecmp(125.0);
            skill->SetRatio(1.0);
            skill->SetPlus(3752.0);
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
    Skill1215Stub() : SkillStub(1215)
    {
        cls = 5;
        name = L"狂·见血封喉";
        nativename = "狂·见血封喉";
        icon = "狂见血封喉.dds";
        max_level = 1;
        type = 1;
        apcost = 0;
        arrowcost = 0;
        apgain = 10;
        attr = 1;
        rank = 31;
        eventflag = 0;
        is_senior = 1;
        time_type = 0;
        showorder = 1719;
        allow_land = 1;
        allow_air = 1;
        allow_water = 1;
        allow_ride = 0;
        auto_attack = 1;
        long_range = 0;
        restrict_corpse = 0;
        allow_forms = 1;
        range.type = 0;
        doenchant = 1;
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        restrict_weapons.push_back(21484);
        effect = "刺客_致盲.sgc";
        pre_skills.push_back(std::pair<ID, int>(1047, 10));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill1215Stub() {}
#ifdef _SKILL_SERVER
    float GetHitrate(Skill *skill) const
    {
        return 2.7;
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
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        v3 = skill->GetVictim();
        v3->SetTime(12000.0);
        v4 = skill->GetVictim();
        v4->SetRatio(0.25);
        v5 = skill->GetVictim();
        v5->SetShowicon(0);
        v6 = skill->GetVictim();
        v6->SetSlowpray(1);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 1500000, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
#ifdef _SKILL_SERVER
    int GetAttackspeed(Skill *skill) const
    {
        return 6;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 10000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 1900;
    }
    float GetPraydistance(Skill *skill) const
    {
        PlayerWrapper *Player;
        Player = skill->GetPlayer();
        return Player->GetRange();
    }
    int GetRequiredItem(Skill *skill) const
    {
        static const int array[10] = { 23108, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 99, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 1500000, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
    float GetAttackdistance(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_SERVER
    float GetEffectdistance(Skill *skill) const
    {
        return 22.1;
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
        return 175.0;
    }
    float GetRadius(Skill *skill) const
    {
        return 0.0;
    }
};
}
#endif
