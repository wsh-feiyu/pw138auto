#ifndef __CPPGEN_GNET_SKILL1724
#define __CPPGEN_GNET_SKILL1724
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1724 : public Skill
{
public:
    enum { SKILL_ID = 1724 };
    Skill1724() : Skill(SKILL_ID) {}
};
#endif
class Skill1724Stub : public SkillStub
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
            return 833;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            Player = skill->GetPlayer();
            Player->SetDecmp(14.6);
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
            return 634;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            int Attack;
            PlayerWrapper *v4;
            Player = skill->GetPlayer();
            Player->SetDecmp(58.400002);
            skill->SetPlus(6300.0);
            skill->SetRatio(0.5);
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
    Skill1724Stub() : SkillStub(1724)
    {
        cls = 8;
        name = L"真·回风落雁";
        nativename = "真·回风落雁";
        icon = "真回风落雁.dds";
        max_level = 1;
        type = 1;
        apcost = 15;
        arrowcost = 0;
        apgain = 0;
        attr = 1;
        rank = 21;
        eventflag = 0;
        is_senior = 1;
        time_type = 0;
        showorder = 1102;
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
        restrict_weapons.push_back(1);
        effect = "剑灵_悲悯剑劲.sgc";
        pre_skills.push_back(std::pair<ID, int>(1531, 10));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill1724Stub() {}
#ifdef _SKILL_SERVER
    float GetHitrate(Skill *skill) const
    {
        return (long double)skill->GetLevel() * 0.25 + 2.2;
    }
#endif
#ifdef _SKILL_SERVER
    float GetTalent0(PlayerWrapper *player) const
    {
        return (long double)player->GetAttack();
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
        PlayerWrapper *Player;
        PlayerWrapper *v5;
        PlayerWrapper *v6;
        PlayerWrapper *v7;
        PlayerWrapper *v8;
        PlayerWrapper *v9;
        PlayerWrapper *v10;
        int Maxhp;
        PlayerWrapper *v12;
        int Hp;
        PlayerWrapper *v14;
        PlayerWrapper *v15;
        PlayerWrapper *v16;
        double v18;
        double v19;
        double v20;
        float v21;
        float d;
        float da;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        d = (long double)skill->GetT0() * 0.048;
        v3 = skill->GetVictim();
        v3->SetRatio(d);
        Player = skill->GetPlayer();
        if ( Player->GetIsplayer() )
        {
        v5 = skill->GetPlayer();
        v21 = (long double)v5->GetMaxhp() * 0.5;
        }
        else
        {
        v21 = 1000000.0;
        }
        v6 = skill->GetVictim();
        v6->SetAmount(v21);
        v7 = skill->GetVictim();
        v7->SetValue(0.0);
        v8 = skill->GetVictim();
        v8->SetTriggerbladecharge(1);
        v9 = skill->GetVictim();
        v9->SetProbability(100.0);
        v10 = skill->GetPlayer();
        Maxhp = v10->GetMaxhp();
        v20 = (long double)Maxhp + (long double)Maxhp;
        v12 = skill->GetPlayer();
        Hp = v12->GetHp();
        v19 = v20 - ((long double)Hp + (long double)Hp);
        v14 = skill->GetPlayer();
        v18 = v19 / (long double)v14->GetMaxhp();
        da = (long double)skill->GetT0() * v18;
        v15 = skill->GetVictim();
        v15->SetValue(da);
        v16 = skill->GetVictim();
        v16->SetPhysichurt(1);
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
        return 4;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 15000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 634;
    }
    float GetPraydistance(Skill *skill) const
    {
        return 20.0;
    }
    int GetRequiredItem(Skill *skill) const
    {
        static const int array[10] = { 27622, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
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
        return 25.0;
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
        return 73.0;
    }
    float GetRadius(Skill *skill) const
    {
        return (long double)(skill->GetLevel() + 5);
    }
};
}
#endif
