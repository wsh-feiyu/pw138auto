#ifndef __CPPGEN_GNET_SKILL974
#define __CPPGEN_GNET_SKILL974
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill974 : public Skill
{
public:
    enum { SKILL_ID = 974 };
    Skill974() : Skill(SKILL_ID) {}
};
#endif
class Skill974Stub : public SkillStub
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
            return 1500;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            float dec;
            dec = (long double)(18 * skill->GetLevel() + 500) * 0.2;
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
            return 1000;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            int Magicattack;
            PlayerWrapper *v4;
            float v5;
            float dec;
            dec = (long double)(18 * skill->GetLevel() + 500) * 0.8;
            Player = skill->GetPlayer();
            Player->SetDecmp(dec);
            v5 = (float)(159 * skill->GetLevel() + 7760);
            skill->SetPlus(v5);
            skill->SetRatio(1.0);
            Magicattack = skill->GetMagicattack();
            skill->SetEarthdamage(Magicattack);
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
    Skill974Stub() : SkillStub(974)
    {
        cls = 1;
        name = L"狂·地纳天元";
        nativename = "狂·地纳天元";
        icon = "狂-地纳天元.dds";
        max_level = 10;
        type = 1;
        apcost = 30;
        arrowcost = 0;
        apgain = 0;
        attr = 6;
        rank = 32;
        eventflag = 0;
        time_type = 0;
        showorder = 2258;
        allow_land = 1;
        allow_air = 1;
        allow_water = 1;
        allow_ride = 0;
        auto_attack = 0;
        long_range = 0;
        restrict_corpse = 0;
        allow_forms = 1;
        range.type = 3;
        doenchant = 1;
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        restrict_weapons.push_back(292);
        restrict_weapons.push_back(0);
        effect = "沙陷.sgc";
        pre_skills.push_back(std::pair<ID, int>(485, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill974Stub() {}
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
        PlayerWrapper *v14;
        PlayerWrapper *v15;
        PlayerWrapper *v16;
        PlayerWrapper *v17;
        PlayerWrapper *v18;
        PlayerWrapper *v19;
        PlayerWrapper *v20;
        PlayerWrapper *v21;
        float v23;
        float v24;
        float v25;
        float v26;
        float v27;
        double v28;
        double v29;
        double v30;
        float d;
        float da;
        float db;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        v23 = (float)(400 * skill->GetLevel() + 6000);
        v3 = skill->GetVictim();
        v3->SetTime(v23);
        v30 = (long double)skill->GetLevel() * 0.01 + 0.3;
        d = (long double)skill->GetT2() * 0.01 * 0.05 + v30;
        v4 = skill->GetVictim();
        v4->SetRatio(d);
        v5 = skill->GetVictim();
        v5->SetShowicon(0);
        v6 = skill->GetVictim();
        v6->SetReducewater(1);
        v7 = skill->GetVictim();
        v7->SetProbability(100.0);
        v24 = (float)(400 * skill->GetLevel() + 6000);
        v8 = skill->GetVictim();
        v8->SetTime(v24);
        v29 = (long double)skill->GetLevel() * 0.01 + 0.3;
        da = (long double)skill->GetT2() * 0.01 * 0.05 + v29;
        v9 = skill->GetVictim();
        v9->SetRatio(da);
        v10 = skill->GetVictim();
        v10->SetShowicon(0);
        v11 = skill->GetVictim();
        v11->SetReducefire(1);
        v12 = skill->GetVictim();
        v12->SetProbability(100.0);
        v25 = (float)(400 * skill->GetLevel() + 6000);
        v13 = skill->GetVictim();
        v13->SetTime(v25);
        v28 = (long double)skill->GetLevel() * 0.01 + 0.3;
        db = (long double)skill->GetT2() * 0.01 * 0.05 + v28;
        v14 = skill->GetVictim();
        v14->SetRatio(db);
        v15 = skill->GetVictim();
        v15->SetShowicon(0);
        v16 = skill->GetVictim();
        v16->SetReducesoil(1);
        v17 = skill->GetVictim();
        v17->SetProbability(40.0);
        v26 = (float)(15000 - 600 * skill->GetLevel());
        v18 = skill->GetVictim();
        v18->SetTime(v26);
        v19 = skill->GetVictim();
        v19->SetShowicon(0);
        v27 = (float)(150 * skill->GetLevel() + 2000);
        v20 = skill->GetVictim();
        v20->SetAmount(v27);
        v21 = skill->GetVictim();
        v21->SetFallen(1);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 8050000, 15106495, 17138567, 20501121, 24375500, 27625933, 34622488, 39214501, 46832287, 55597671 };
        return array[skill->GetLevel() - 1];
    }
#ifdef _SKILL_SERVER
    int GetAttackspeed(Skill *skill) const
    {
        return 20;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 25000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 1000;
    }
    float GetPraydistance(Skill *skill) const
    {
        return (long double)skill->GetLevel() * 0.5 + 25.0;
    }
    int GetRequiredItem(Skill *skill) const
    {
        static const int array[10] = { 20407, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 100, 102, 104, 106, 108, 110, 112, 114, 116, 118 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 8050000, 15106495, 17138567, 20501121, 24375500, 27625933, 34622488, 39214501, 46832287, 55597671 };
        return array[skill->GetLevel() - 1];
    }
    float GetAttackdistance(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_SERVER
    float GetEffectdistance(Skill *skill) const
    {
        return (long double)skill->GetLevel() * 0.5 + 35.0;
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
        return (long double)(18 * skill->GetLevel() + 500);
    }
    float GetRadius(Skill *skill) const
    {
        return (long double)skill->GetLevel() * 0.4 + 8.0;
    }
};
}
#endif
