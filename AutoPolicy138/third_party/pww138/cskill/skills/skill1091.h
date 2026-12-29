#ifndef __CPPGEN_GNET_SKILL1091
#define __CPPGEN_GNET_SKILL1091
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1091 : public Skill
{
public:
    enum { SKILL_ID = 1091 };
    Skill1091() : Skill(SKILL_ID) {}
};
#endif
class Skill1091Stub : public SkillStub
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
            return 2500;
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
            return 500;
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
    Skill1091Stub() : SkillStub(1091)
    {
        cls = 127;
        name = L"九渊-神奴召唤体2";
        nativename = "九渊-神奴召唤体2";
        icon = "";
        max_level = 10;
        type = 2;
        apcost = 0;
        arrowcost = 0;
        apgain = 0;
        cpgain = 0;
        attr = 2;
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
        allow_forms = 1;
        range.type = 2;
        doenchant = 1;
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        effect = "魔.sgc";
        pre_skills.push_back(std::pair<ID, int>(0, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill1091Stub() {}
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
        PlayerWrapper *v22;
        PlayerWrapper *v23;
        PlayerWrapper *v24;
        PlayerWrapper *v25;
        PlayerWrapper *v26;
        PlayerWrapper *v27;
        PlayerWrapper *v28;
        PlayerWrapper *v29;
        float d;
        float da;
        float db;
        float dc;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        v3 = skill->GetVictim();
        v3->SetTime(15000.0);
        d = (long double)skill->GetLevel() * 0.5;
        v4 = skill->GetVictim();
        v4->SetRatio(d);
        v5 = skill->GetVictim();
        v5->SetShowicon(0);
        v6 = skill->GetVictim();
        v6->SetAmount(0.0);
        v7 = skill->GetVictim();
        v7->SetValue(1.0);
        v8 = skill->GetVictim();
        v8->SetIncattack2(1);
        v9 = skill->GetVictim();
        v9->SetProbability(100.0);
        v10 = skill->GetVictim();
        v10->SetTime(15000.0);
        da = (long double)skill->GetLevel() * 0.5;
        v11 = skill->GetVictim();
        v11->SetRatio(da);
        v12 = skill->GetVictim();
        v12->SetShowicon(0);
        v13 = skill->GetVictim();
        v13->SetAmount(0.0);
        v14 = skill->GetVictim();
        v14->SetValue(1.0);
        v15 = skill->GetVictim();
        v15->SetIncmagic2(1);
        v16 = skill->GetVictim();
        v16->SetProbability(100.0);
        v17 = skill->GetVictim();
        v17->SetTime(15000.0);
        db = (long double)skill->GetLevel() * 0.5;
        v18 = skill->GetVictim();
        v18->SetRatio(db);
        v19 = skill->GetVictim();
        v19->SetShowicon(0);
        v20 = skill->GetVictim();
        v20->SetAmount(0.0);
        v21 = skill->GetVictim();
        v21->SetValue(1.0);
        v22 = skill->GetVictim();
        v22->SetIncdefence2(1);
        v23 = skill->GetVictim();
        v23->SetProbability(100.0);
        v24 = skill->GetVictim();
        v24->SetTime(15000.0);
        dc = (long double)skill->GetLevel() * 0.5;
        v25 = skill->GetVictim();
        v25->SetRatio(dc);
        v26 = skill->GetVictim();
        v26->SetShowicon(0);
        v27 = skill->GetVictim();
        v27->SetAmount(0.0);
        v28 = skill->GetVictim();
        v28->SetValue(1.0);
        v29 = skill->GetVictim();
        v29->SetIncresist2(1);
        return 1;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 0;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 500;
    }
    float GetPraydistance(Skill *skill) const
    {
        return 45.0;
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
        return 45.0;
    }
};
}
#endif
