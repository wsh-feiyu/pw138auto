#ifndef __CPPGEN_GNET_SKILL616
#define __CPPGEN_GNET_SKILL616
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill616 : public Skill
{
public:
    enum { SKILL_ID = 616 };
    Skill616() : Skill(SKILL_ID) {}
};
#endif
class Skill616Stub : public SkillStub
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
            Player = skill->GetPlayer();
            Player->SetDecmp(32.0);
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
            return 600;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            int Attack;
            PlayerWrapper *v4;
            Player = skill->GetPlayer();
            Player->SetDecmp(128.0);
            skill->SetPlus(0.0);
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
    Skill616Stub() : SkillStub(616)
    {
        cls = 6;
        name = L"真·蛇蝎之矢";
        nativename = "真·蛇蝎之矢";
        icon = "蛇蝎之矢1.dds";
        max_level = 1;
        type = 1;
        apcost = 0;
        arrowcost = 0;
        apgain = 10;
        attr = 1;
        rank = 20;
        eventflag = 0;
        is_senior = 1;
        time_type = 0;
        showorder = 1314;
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
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        restrict_weapons.push_back(13);
        effect = "1蛇蝎之矢.sgc";
        pre_skills.push_back(std::pair<ID, int>(246, 10));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill616Stub() {}
#ifdef _SKILL_SERVER
    float GetHitrate(Skill *skill) const
    {
        return 1.5;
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
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        v3 = skill->GetVictim();
        v3->SetTime(15000.0);
        v4 = skill->GetVictim();
        v4->SetShowicon(0);
        v5 = skill->GetVictim();
        v5->SetAmount(5093.0);
        v6 = skill->GetVictim();
        v6->SetToxic(1);
        v7 = skill->GetVictim();
        v7->SetProbability(100.0);
        v8 = skill->GetVictim();
        v8->SetTime(15000.0);
        v9 = skill->GetVictim();
        v9->SetShowicon(0);
        v10 = skill->GetVictim();
        v10->SetAmount(500.0);
        v11 = skill->GetVictim();
        v11->SetMagicleak(1);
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
        return 21;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 8000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 600;
    }
    float GetPraydistance(Skill *skill) const
    {
        PlayerWrapper *Player;
        Player = skill->GetPlayer();
        return Player->GetRange();
    }
    int GetRequiredItem(Skill *skill) const
    {
        static const int array[10] = { 9689, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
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
        PlayerWrapper *Player;
        Player = skill->GetPlayer();
        return Player->GetRange() + 5.0;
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
        return -4000;
    }
#endif
    float GetGpcost(Skill *skill) const
    {
        return 0.0;
    }
    float GetMpcost(Skill *skill) const
    {
        return 160.0;
    }
    float GetRadius(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_CLIENT
    int GetIntroduction (Skill * skill, wchar_t * buffer, int length, wchar_t * format) const
        {
            return _snwprintf (buffer, length, format, 160);

        }
#endif
};
}
#endif
