#ifndef __CPPGEN_GNET_SKILL1042
#define __CPPGEN_GNET_SKILL1042
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1042 : public Skill
{
public:
    enum { SKILL_ID = 1042 };
    Skill1042() : Skill(SKILL_ID) {}
};
#endif
class Skill1042Stub : public SkillStub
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
            float dec;
            dec = (long double)(9 * skill->GetLevel() + 27) * 0.2;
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
            return 1800;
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
            dec = (long double)(9 * skill->GetLevel() + 27) * 0.8;
            Player = skill->GetPlayer();
            Player->SetDecmp(dec);
            deca = (long double)skill->GetLevel() * 0.03 + 0.2;
            skill->SetRatio(deca);
            Level = skill->GetLevel();
            v4 = 6 * skill->GetLevel() * Level;
            v7 = (float)(140 * skill->GetLevel() + v4 + 550);
            skill->SetPlus(v7);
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
    Skill1042Stub() : SkillStub(1042)
    {
        cls = 5;
        name = L"一苇渡江";
        nativename = "一苇渡江";
        icon = "一苇渡江.dds";
        max_level = 10;
        type = 1;
        apcost = 0;
        arrowcost = 0;
        apgain = 20;
        attr = 1;
        rank = 3;
        eventflag = 0;
        time_type = 0;
        showorder = 1714;
        allow_land = 1;
        allow_air = 1;
        allow_water = 1;
        allow_ride = 0;
        auto_attack = 1;
        long_range = 0;
        restrict_corpse = 0;
        allow_forms = 1;
        range.type = 3;
        doenchant = 1;
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        restrict_weapons.push_back(21484);
        effect = "刺客_撕裂伤口.sgc";
        pre_skills.push_back(std::pair<ID, int>(1026, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill1042Stub() {}
#ifdef _SKILL_SERVER
    float GetHitrate(Skill *skill) const
    {
        return (long double)skill->GetLevel() * 0.06 + 1.8;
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
        PlayerWrapper *v4;
        PlayerWrapper *v5;
        PlayerWrapper *v6;
        double v8;
        float d;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        v3 = skill->GetVictim();
        v3->SetTime(18000.0);
        v4 = skill->GetVictim();
        v4->SetShowicon(0);
        v8 = (long double)skill->GetLevel() * 0.03 + 0.4;
        d = (long double)skill->GetT0() * v8;
        v5 = skill->GetVictim();
        v5->SetAmount(d);
        v6 = skill->GetVictim();
        v6->SetBleeding(1);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 11800, 17300, 24600, 34200, 47000, 64000, 87000, 118000, 160000, 239000 };
        return array[skill->GetLevel() - 1];
    }
#ifdef _SKILL_SERVER
    int GetAttackspeed(Skill *skill) const
    {
        return 5;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 6000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 1800;
    }
    float GetPraydistance(Skill *skill) const
    {
        PlayerWrapper *Player;
        Player = skill->GetPlayer();
        return Player->GetRange();
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 29, 34, 39, 44, 49, 54, 59, 64, 69, 74 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 15000, 22000, 32000, 45000, 62000, 85000, 120000, 160000, 210000, 320000 };
        return array[skill->GetLevel() - 1];
    }
    float GetAttackdistance(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_SERVER
    float GetEffectdistance(Skill *skill) const
    {
        return 20.5;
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
        return 20;
    }
#endif
    float GetGpcost(Skill *skill) const
    {
        return 0.0;
    }
    float GetMpcost(Skill *skill) const
    {
        return (long double)(9 * skill->GetLevel() + 27);
    }
    float GetRadius(Skill *skill) const
    {
        return 10.0;
    }
};
}
#endif
