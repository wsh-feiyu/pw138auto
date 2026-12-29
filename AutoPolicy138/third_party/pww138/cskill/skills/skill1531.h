#ifndef __CPPGEN_GNET_SKILL1531
#define __CPPGEN_GNET_SKILL1531
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1531 : public Skill
{
public:
    enum { SKILL_ID = 1531 };
    Skill1531() : Skill(SKILL_ID) {}
};
#endif
class Skill1531Stub : public SkillStub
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
            float dec;
            dec = (long double)(6 * skill->GetLevel() + 13) * 0.2;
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
            return 634;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            int Level;
            int v4;
            int Attack;
            PlayerWrapper *v6;
            float v7;
            float dec;
            float deca;
            dec = (long double)(6 * skill->GetLevel() + 13) * 0.8;
            Player = skill->GetPlayer();
            Player->SetDecmp(dec);
            Level = skill->GetLevel();
            v4 = 6 * skill->GetLevel() * Level;
            v7 = (float)(130 * skill->GetLevel() + v4 + 900);
            skill->SetPlus(v7);
            deca = (long double)skill->GetLevel() * 0.05;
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
    Skill1531Stub() : SkillStub(1531)
    {
        cls = 8;
        name = L"回风落雁";
        nativename = "回风落雁";
        icon = "回风落雁.dds";
        max_level = 10;
        type = 1;
        apcost = 15;
        arrowcost = 0;
        apgain = 0;
        attr = 1;
        rank = 2;
        eventflag = 0;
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
        pre_skills.push_back(std::pair<ID, int>(1528, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill1531Stub() {}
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
        PlayerWrapper *v11;
        PlayerWrapper *v12;
        PlayerWrapper *v13;
        PlayerWrapper *v14;
        double v16;
        double v17;
        double Maxhp;
        float v19;
        float d;
        float da;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        d = (long double)skill->GetT0() * 0.04;
        v3 = skill->GetVictim();
        v3->SetRatio(d);
        Player = skill->GetPlayer();
        if ( Player->GetIsplayer() )
        {
        v5 = skill->GetPlayer();
        v19 = (long double)v5->GetMaxhp() * 0.5;
        }
        else
        {
        v19 = 1000000.0;
        }
        v6 = skill->GetVictim();
        v6->SetAmount(v19);
        v7 = skill->GetVictim();
        v7->SetValue(0.0);
        v8 = skill->GetVictim();
        v8->SetTriggerbladecharge(1);
        v9 = skill->GetVictim();
        v9->SetProbability(100.0);
        v10 = skill->GetPlayer();
        Maxhp = (double)v10->GetMaxhp();
        v11 = skill->GetPlayer();
        v17 = Maxhp - (long double)v11->GetHp();
        v12 = skill->GetPlayer();
        v16 = v17 / (long double)v12->GetMaxhp();
        da = (long double)skill->GetT0() * v16;
        v13 = skill->GetVictim();
        v13->SetValue(da);
        v14 = skill->GetVictim();
        v14->SetPhysichurt(1);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 9200, 13900, 20000, 28100, 38900, 53200, 72400, 98300, 133000, 181000 };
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
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 26, 31, 36, 41, 46, 51, 56, 61, 66, 71 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 12000, 18000, 26000, 37000, 51000, 70000, 96000, 130000, 180000, 240000 };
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
        return (long double)(6 * skill->GetLevel() + 13);
    }
    float GetRadius(Skill *skill) const
    {
        return (long double)(skill->GetLevel() + 5);
    }
};
}
#endif
