#ifndef __CPPGEN_GNET_SKILL1556
#define __CPPGEN_GNET_SKILL1556
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1556 : public Skill
{
public:
    enum { SKILL_ID = 1556 };
    Skill1556() : Skill(SKILL_ID) {}
};
#endif
class Skill1556Stub : public SkillStub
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
            return 1100;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            float dec;
            dec = (long double)(12 * skill->GetLevel() - 10) * 0.2;
            Player = skill->GetPlayer();
            Player->SetDecmp(dec);
            v3 = skill->GetPlayer();
            v3->SetPray(1);
        }
        bool Interrupt(Skill *skill) const
        {
            int Rand;
            Rand = skill->GetRand();
            return Rand < 25 - 2 * skill->GetLevel();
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
            return 633;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            int Level;
            int v4;
            int Magicattack;
            PlayerWrapper *v6;
            float v7;
            float dec;
            float deca;
            dec = (long double)(12 * skill->GetLevel() - 10) * 0.8;
            Player = skill->GetPlayer();
            Player->SetDecmp(dec);
            Level = skill->GetLevel();
            v4 = 6 * skill->GetLevel() * Level;
            v7 = (float)(112 * skill->GetLevel() + v4 - 78);
            skill->SetPlus(v7);
            deca = (long double)skill->GetLevel() * 0.1 + 1.0;
            skill->SetRatio(deca);
            Magicattack = skill->GetMagicattack();
            skill->SetFiredamage(Magicattack);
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
    Skill1556Stub() : SkillStub(1556)
    {
        cls = 9;
        name = L"贯日重击";
        nativename = "贯日重击";
        icon = "贯日重击.dds";
        max_level = 10;
        type = 1;
        apcost = 0;
        arrowcost = 0;
        apgain = 10;
        attr = 4;
        rank = 0;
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
        effect = "魅灵_风泣.sgc";
        pre_skills.push_back(std::pair<ID, int>(0, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill1556Stub() {}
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
        PlayerWrapper *v10;
        PlayerWrapper *v11;
        PlayerWrapper *v12;
        PlayerWrapper *v13;
        float v15;
        float v16;
        double v17;
        float d;
        float da;
        float db;
        float dc;
        float dd;
        d = (long double)(4 * skill->GetLevel()) + 50.0;
        Victim = skill->GetVictim();
        Victim->SetProbability(d);
        v15 = (float)(500 * skill->GetLevel() + 10000);
        v3 = skill->GetVictim();
        v3->SetTime(v15);
        v17 = (long double)skill->GetLevel() * 0.02 + 0.1;
        da = (long double)skill->GetT2() * 0.001 + v17;
        v4 = skill->GetVictim();
        v4->SetRatio(da);
        v5 = skill->GetVictim();
        v5->SetShowicon(0);
        v6 = skill->GetVictim();
        v6->SetReducefire(1);
        db = (long double)(4 * skill->GetLevel()) + 50.0;
        v7 = skill->GetVictim();
        v7->SetProbability(db);
        v16 = (float)(500 * skill->GetLevel() + 10000);
        v8 = skill->GetVictim();
        v8->SetTime(v16);
        dc = (long double)skill->GetLevel() * 0.02 + 0.1;
        v9 = skill->GetVictim();
        v9->SetRatio(dc);
        v10 = skill->GetVictim();
        v10->SetShowicon(0);
        dd = (long double)skill->GetLevel() * 0.02 + 0.1;
        v11 = skill->GetVictim();
        v11->SetAmount(dd);
        v12 = skill->GetVictim();
        v12->SetValue(0.0);
        v13 = skill->GetVictim();
        v13->SetDeformity(1);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 0, 300, 1200, 2800, 5200, 8400, 12800, 18600, 26300, 36500 };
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
        return 3000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 633;
    }
    float GetPraydistance(Skill *skill) const
    {
        PlayerWrapper *Player;
        Player = skill->GetPlayer();
        return Player->GetPrayrangeplus() + 20.0;
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 0, 5, 10, 15, 20, 25, 30, 35, 40, 45 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 0, 290, 1300, 3300, 6300, 10000, 16000, 24000, 34000, 48000 };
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
        return (long double)(12 * skill->GetLevel() - 10);
    }
    float GetRadius(Skill *skill) const
    {
        return (long double)(skill->GetLevel() + 10);
    }
};
}
#endif
