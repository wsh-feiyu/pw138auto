#ifndef __CPPGEN_GNET_SKILL1512
#define __CPPGEN_GNET_SKILL1512
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1512 : public Skill
{
public:
    enum { SKILL_ID = 1512 };
    Skill1512() : Skill(SKILL_ID) {}
};
#endif
class Skill1512Stub : public SkillStub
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
            return 350;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            float dec;
            dec = (long double)(6 * skill->GetLevel() - 2) * 0.2;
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
            return 750;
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
            dec = (long double)(6 * skill->GetLevel() - 2) * 0.8;
            Player = skill->GetPlayer();
            Player->SetDecmp(dec);
            Level = skill->GetLevel();
            v4 = 5 * Level * skill->GetLevel();
            v7 = (float)(30 * skill->GetLevel() + v4 + 160);
            skill->SetPlus(v7);
            deca = (long double)skill->GetLevel() * 0.05 + 0.5;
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
    Skill1512Stub() : SkillStub(1512)
    {
        cls = 8;
        name = L"圆月横扫";
        nativename = "圆月横扫";
        icon = "圆月横扫.dds";
        max_level = 10;
        type = 1;
        apcost = 0;
        arrowcost = 0;
        apgain = 12;
        attr = 1;
        rank = 0;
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
        range.type = 2;
        doenchant = 1;
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        restrict_weapons.push_back(1);
        effect = "剑灵_虚空剑劲.sgc";
        pre_skills.push_back(std::pair<ID, int>(0, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill1512Stub() {}
#ifdef _SKILL_SERVER
    float GetHitrate(Skill *skill) const
    {
        return (long double)skill->GetLevel() * 0.15 + 2.0;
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
        float v10;
        float d;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        d = (long double)skill->GetT0() * 0.04;
        v3 = skill->GetVictim();
        v3->SetRatio(d);
        Player = skill->GetPlayer();
        if ( Player->GetIsplayer() )
        {
        v5 = skill->GetPlayer();
        v10 = (long double)v5->GetMaxhp() * 0.5;
        }
        else
        {
        v10 = 1000000.0;
        }
        v6 = skill->GetVictim();
        v6->SetAmount(v10);
        v7 = skill->GetVictim();
        v7->SetValue(0.0);
        v8 = skill->GetVictim();
        v8->SetTriggerbladecharge(1);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 100, 850, 2100, 4100, 7000, 10900, 16100, 23000, 32000, 44100 };
        return array[skill->GetLevel() - 1];
    }
#ifdef _SKILL_SERVER
    int GetAttackspeed(Skill *skill) const
    {
        return 7;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 9000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 750;
    }
    float GetPraydistance(Skill *skill) const
    {
        PlayerWrapper *Player;
        Player = skill->GetPlayer();
        return Player->GetRange();
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 3, 8, 13, 18, 23, 28, 33, 38, 43, 48 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 100, 850, 2400, 4900, 8600, 14000, 21000, 30000, 42000, 58000 };
        return array[skill->GetLevel() - 1];
    }
    float GetAttackdistance(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_SERVER
    float GetEffectdistance(Skill *skill) const
    {
        return 11.7;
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
        return (long double)(6 * skill->GetLevel() - 2);
    }
    float GetRadius(Skill *skill) const
    {
        return (long double)(skill->GetLevel() + 5);
    }
};
}
#endif
