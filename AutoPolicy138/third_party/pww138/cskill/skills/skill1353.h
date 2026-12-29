#ifndef __CPPGEN_GNET_SKILL1353
#define __CPPGEN_GNET_SKILL1353
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1353 : public Skill
{
public:
    enum { SKILL_ID = 1353 };
    Skill1353() : Skill(SKILL_ID) {}
};
#endif
class Skill1353Stub : public SkillStub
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
    Skill1353Stub() : SkillStub(1353)
    {
        cls = 127;
        name = L"帮战全攻击防御状态";
        nativename = "帮战全攻击防御状态";
        icon = "";
        max_level = 10;
        type = 4;
        apcost = 0;
        arrowcost = 0;
        apgain = 0;
        cpgain = 0;
        attr = 0;
        rank = 0;
        eventflag = 0;
        time_type = 0;
        showorder = 0;
        allow_land = 1;
        allow_air = 0;
        allow_water = 0;
        allow_ride = 0;
        auto_attack = 0;
        long_range = 0;
        restrict_corpse = 0;
        allow_forms = 0;
        range.type = 0;
        doenchant = 1;
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        effect = "";
        pre_skills.push_back(std::pair<ID, int>(0, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill1353Stub() {}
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
        float d;
        float da;
        float db;
        float dc;
        Victim = skill->GetVictim();
        Victim->SetTime(9000000.0);
        d = (long double)skill->GetLevel() * 0.5;
        v3 = skill->GetVictim();
        v3->SetRatio(d);
        v4 = skill->GetVictim();
        v4->SetValue(8.0);
        v5 = skill->GetVictim();
        v5->SetIncattack3(1);
        v6 = skill->GetVictim();
        v6->SetTime(9000000.0);
        da = (long double)skill->GetLevel() * 0.5;
        v7 = skill->GetVictim();
        v7->SetRatio(da);
        v8 = skill->GetVictim();
        v8->SetValue(8.0);
        v9 = skill->GetVictim();
        v9->SetIncmagic3(1);
        v10 = skill->GetVictim();
        v10->SetTime(9000000.0);
        db = (long double)skill->GetLevel() * 0.5;
        v11 = skill->GetVictim();
        v11->SetRatio(db);
        v12 = skill->GetVictim();
        v12->SetValue(8.0);
        v13 = skill->GetVictim();
        v13->SetIncdefence3(1);
        v14 = skill->GetVictim();
        v14->SetTime(9000000.0);
        dc = (long double)skill->GetLevel() * 0.5;
        v15 = skill->GetVictim();
        v15->SetRatio(dc);
        v16 = skill->GetVictim();
        v16->SetValue(8.0);
        v17 = skill->GetVictim();
        v17->SetIncresist3(1);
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
        return 100.0;
    }
    float GetAttackdistance(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_SERVER
    float GetEffectdistance(Skill *skill) const
    {
        return 100.0;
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
        return 0.0;
    }
};
}
#endif
