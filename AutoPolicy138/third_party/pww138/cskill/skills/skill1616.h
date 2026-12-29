#ifndef __CPPGEN_GNET_SKILL1616
#define __CPPGEN_GNET_SKILL1616
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1616 : public Skill
{
public:
    enum { SKILL_ID = 1616 };
    Skill1616() : Skill(SKILL_ID) {}
};
#endif
class Skill1616Stub : public SkillStub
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
            return 2000;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            Player = skill->GetPlayer();
            Player->SetPray(1);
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
            return 50;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            Player = skill->GetPlayer();
            Player->SetDisappear(1);
            v3 = skill->GetPlayer();
            v3->SetPerform(1);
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
    Skill1616Stub() : SkillStub(1616)
    {
        cls = 127;
        name = L"震怒幻影";
        nativename = "震怒幻影";
        icon = "震怒幻影.dds";
        max_level = 10;
        type = 3;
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
        effect = "";
        pre_skills.push_back(std::pair<ID, int>(0, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill1616Stub() {}
#ifdef _SKILL_SERVER
    float GetHitrate(Skill *skill) const
    {
        return 1.0;
    }
#endif
#ifdef _SKILL_SERVER
    float GetTalent1(PlayerWrapper *player) const
    {
        return (long double)player->GetRand();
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
        float v17;
        float v18;
        double v19;
        float v20;
        double v21;
        float v22;
        double T1;
        float d;
        float v25;
        float v26;
        T1 = (double)skill->GetT1();
        if ( (long double)(4 * skill->GetLevel() + 50) <= T1 )
        d = 0.0;
        else
        d = 100.0;
        Victim = skill->GetVictim();
        Victim->SetProbability(d);
        v17 = (float)(200 * skill->GetLevel() + 1000);
        v3 = skill->GetVictim();
        v3->SetAmount(v17);
        v25 = ((long double)skill->GetLevel() * 0.2 + 1.0) * 4.0;
        v4 = skill->GetVictim();
        v4->SetValue(v25);
        v5 = skill->GetVictim();
        v5->SetKnockup(1);
        v21 = (double)skill->GetT1();
        if ( (long double)(4 * skill->GetLevel() + 50) <= v21 )
        v22 = 0.0;
        else
        v22 = 100.0;
        v6 = skill->GetVictim();
        v6->SetProbability(v22);
        v26 = ((long double)skill->GetLevel() * 0.2 + 1.0) * 4.0;
        v7 = skill->GetVictim();
        v7->SetValue(v26);
        v8 = skill->GetVictim();
        v8->SetRepel(1);
        v19 = (double)skill->GetT1();
        if ( (long double)(4 * skill->GetLevel() + 50) <= v19 )
        v20 = 0.0;
        else
        v20 = 100.0;
        v9 = skill->GetVictim();
        v9->SetProbability(v20);
        v18 = (float)(200 * skill->GetLevel() + 2000);
        v10 = skill->GetVictim();
        v10->SetTime(v18);
        v11 = skill->GetVictim();
        v11->SetShowicon(0);
        v12 = skill->GetVictim();
        v12->SetSealed(1);
        v13 = skill->GetVictim();
        v13->SetProbability(100.0);
        v14 = skill->GetVictim();
        v14->SetValue(1.0);
        v15 = skill->GetVictim();
        v15->SetPhysichurt(1);
        return 1;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 10000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 50;
    }
    float GetPraydistance(Skill *skill) const
    {
        return 9.0;
    }
    float GetAttackdistance(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_SERVER
    float GetEffectdistance(Skill *skill) const
    {
        return 9.0;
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
        return 9.0;
    }
};
}
#endif
