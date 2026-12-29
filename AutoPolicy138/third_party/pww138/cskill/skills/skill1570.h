#ifndef __CPPGEN_GNET_SKILL1570
#define __CPPGEN_GNET_SKILL1570
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1570 : public Skill
{
public:
    enum { SKILL_ID = 1570 };
    Skill1570() : Skill(SKILL_ID) {}
};
#endif
class Skill1570Stub : public SkillStub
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
            return 5000 - 200 * skill->GetLevel();
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            float dec;
            dec = (long double)(16 * skill->GetLevel() + 36) * 0.2;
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
            return 1400;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            int Level;
            int v4;
            int v5;
            unsigned int v6;
            int Magicattack;
            PlayerWrapper *v8;
            float v9;
            double v10;
            double v11;
            float dec;
            float deca;
            dec = (long double)(16 * skill->GetLevel() + 36) * 0.8;
            Player = skill->GetPlayer();
            Player->SetDecmp(dec);
            Level = skill->GetLevel();
            v4 = 15 * Level * skill->GetLevel();
            v5 = 150 * skill->GetLevel() + v4 + 900;
            v6 = skill->GetCharging() * v5;
            v9 = (float)(v6 / (5000 - 200 * skill->GetLevel()));
            skill->SetPlus(v9);
            v11 = (long double)skill->GetLevel() * 0.2 + 3.0;
            v10 = (long double)skill->GetCharging() * v11;
            deca = v10 / (long double)(5000 - 200 * skill->GetLevel());
            skill->SetRatio(deca);
            Magicattack = skill->GetMagicattack();
            skill->SetFiredamage(Magicattack);
            v8 = skill->GetPlayer();
            v8->SetPerform(1);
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
    Skill1570Stub() : SkillStub(1570)
    {
        cls = 9;
        name = L"弹指神通";
        nativename = "弹指神通";
        icon = "弹指神通.dds";
        max_level = 10;
        type = 1;
        apcost = 0;
        arrowcost = 0;
        apgain = 20;
        attr = 5;
        rank = 2;
        eventflag = 0;
        time_type = 3;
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
        effect = "";
        pre_skills.push_back(std::pair<ID, int>(1568, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill1570Stub() {}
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
        float v14;
        float v15;
        float d;
        float da;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        v14 = (float)(200 * skill->GetLevel() + 1000);
        v3 = skill->GetVictim();
        v3->SetAmount(v14);
        d = ((long double)skill->GetLevel() * 0.2 + 1.0) * 4.0;
        v4 = skill->GetVictim();
        v4->SetValue(d);
        v5 = skill->GetVictim();
        v5->SetKnockup(1);
        v6 = skill->GetVictim();
        v6->SetProbability(100.0);
        da = ((long double)skill->GetLevel() * 0.2 + 1.0) * 4.0;
        v7 = skill->GetVictim();
        v7->SetValue(da);
        v8 = skill->GetVictim();
        v8->SetRepel(1);
        v9 = skill->GetVictim();
        v9->SetProbability(100.0);
        v15 = (float)(200 * skill->GetLevel() + 1200);
        v10 = skill->GetVictim();
        v10->SetTime(v15);
        v11 = skill->GetVictim();
        v11->SetShowicon(0);
        v12 = skill->GetVictim();
        v12->SetSealed(1);
        return 1;
    }
#endif
    bool CheckWorldTag(int world_tag) const
    {
        static const int array[20] = { 1, 137, 121, 122, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        int i;
        for ( i = 0; i <= 19 && array[i]; ++i )
        {
        if ( array[i] == world_tag )
        return 1;
        }
        return 0;
    }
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
        return 30000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 1400;
    }
    float GetPraydistance(Skill *skill) const
    {
        PlayerWrapper *Player;
        Player = skill->GetPlayer();
        return Player->GetPrayrangeplus() + 20.0;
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
        return (long double)(16 * skill->GetLevel() + 36);
    }
    float GetRadius(Skill *skill) const
    {
        return (long double)(skill->GetLevel() + 10);
    }
};
}
#endif
