#ifndef __CPPGEN_GNET_SKILL1345
#define __CPPGEN_GNET_SKILL1345
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1345 : public Skill
{
public:
    enum { SKILL_ID = 1345 };
    Skill1345() : Skill(SKILL_ID) {}
};
#endif
class Skill1345Stub : public SkillStub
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
            return 4000;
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
            int Magicattack;
            PlayerWrapper *Player;
            float r;
            r = (long double)skill->GetLevel() * 0.2 + -1.0;
            skill->SetRatio(r);
            Magicattack = skill->GetMagicattack();
            skill->SetWaterdamage(Magicattack);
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
    Skill1345Stub() : SkillStub(1345)
    {
        cls = 127;
        name = L"PQ相柳20米水伤定身减攻速吟唱";
        nativename = "PQ相柳20米水伤定身减攻速吟唱";
        icon = "";
        max_level = 10;
        type = 1;
        apcost = 0;
        arrowcost = 0;
        apgain = 0;
        cpgain = 0;
        attr = 4;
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
        allow_forms = 1;
        range.type = 2;
        doenchant = 1;
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        effect = "怪物冰球术.sgc";
        pre_skills.push_back(std::pair<ID, int>(0, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill1345Stub() {}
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
        float d;
        float da;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        v3 = skill->GetVictim();
        v3->SetTime(10000.0);
        v4 = skill->GetVictim();
        v4->SetShowicon(0);
        v5 = skill->GetVictim();
        v5->SetFix(1);
        v6 = skill->GetVictim();
        v6->SetProbability(100.0);
        v7 = skill->GetVictim();
        v7->SetTime(10000.0);
        d = (long double)skill->GetLevel() * 0.2;
        v8 = skill->GetVictim();
        v8->SetRatio(d);
        v9 = skill->GetVictim();
        v9->SetShowicon(0);
        v10 = skill->GetVictim();
        v10->SetSlowattack(1);
        v11 = skill->GetVictim();
        v11->SetProbability(100.0);
        v12 = skill->GetVictim();
        v12->SetTime(10000.0);
        da = (long double)skill->GetLevel() * 0.2;
        v13 = skill->GetVictim();
        v13->SetRatio(da);
        v14 = skill->GetVictim();
        v14->SetShowicon(0);
        v15 = skill->GetVictim();
        v15->SetSlowpray(1);
        return 1;
    }
#endif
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
        return 60.0;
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
        return 20.0;
    }
};
}
#endif
