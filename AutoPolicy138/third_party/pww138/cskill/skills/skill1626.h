#ifndef __CPPGEN_GNET_SKILL1626
#define __CPPGEN_GNET_SKILL1626
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1626 : public Skill
{
public:
    enum { SKILL_ID = 1626 };
    Skill1626() : Skill(SKILL_ID) {}
};
#endif
class Skill1626Stub : public SkillStub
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
            return 50;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            Player = skill->GetPlayer();
            Player->SetPray(1);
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
            return 50;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            Player = skill->GetPlayer();
            Player->SetPerform(1);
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
    Skill1626Stub() : SkillStub(1626)
    {
        cls = 127;
        name = L"辅命";
        nativename = "辅命";
        icon = "";
        max_level = 10;
        type = 2;
        apcost = 0;
        arrowcost = 0;
        apgain = 0;
        cpgain = 0;
        attr = 1;
        rank = 0;
        eventflag = 0;
        time_type = 0;
        showorder = 0;
        allow_land = 1;
        allow_air = 1;
        allow_water = 1;
        allow_ride = 0;
        auto_attack = 0;
        long_range = 0;
        restrict_corpse = 0;
        allow_forms = 0;
        range.type = 2;
        doenchant = 1;
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        effect = "怪物治疗术.sgc";
        pre_skills.push_back(std::pair<ID, int>(0, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill1626Stub() {}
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
        float d;
        float da;
        float db;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        d = (long double)skill->GetLevel() * 0.05;
        v3 = skill->GetVictim();
        v3->SetRatio(d);
        v4 = skill->GetVictim();
        v4->SetScaleinchp(1);
        v5 = skill->GetVictim();
        v5->SetProbability(100.0);
        v6 = skill->GetVictim();
        v6->SetTime(60000.0);
        da = (long double)skill->GetLevel() * 0.1;
        v7 = skill->GetVictim();
        v7->SetRatio(da);
        v8 = skill->GetVictim();
        v8->SetShowicon(0);
        v9 = skill->GetVictim();
        v9->SetAmount(0.0);
        v10 = skill->GetVictim();
        v10->SetValue(1.0);
        v11 = skill->GetVictim();
        v11->SetIncattack2(1);
        v12 = skill->GetVictim();
        v12->SetProbability(100.0);
        v13 = skill->GetVictim();
        v13->SetTime(60000.0);
        db = (long double)skill->GetLevel() * 0.1;
        v14 = skill->GetVictim();
        v14->SetRatio(db);
        v15 = skill->GetVictim();
        v15->SetShowicon(0);
        v16 = skill->GetVictim();
        v16->SetAmount(0.0);
        v17 = skill->GetVictim();
        v17->SetValue(1.0);
        v18 = skill->GetVictim();
        v18->SetIncmagic2(1);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
    int GetCoolingtime(Skill *skill) const
    {
        return 0;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 50;
    }
    float GetPraydistance(Skill *skill) const
    {
        return 5.0;
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
    float GetAttackdistance(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_SERVER
    float GetEffectdistance(Skill *skill) const
    {
        return 0.0;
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
        return 0.0;
    }
    float GetRadius(Skill *skill) const
    {
        return 10.0;
    }
};
}
#endif
