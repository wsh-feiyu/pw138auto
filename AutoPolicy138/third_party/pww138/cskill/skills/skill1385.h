#ifndef __CPPGEN_GNET_SKILL1385
#define __CPPGEN_GNET_SKILL1385
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1385 : public Skill
{
public:
    enum { SKILL_ID = 1385 };
    Skill1385() : Skill(SKILL_ID) {}
};
#endif
class Skill1385Stub : public SkillStub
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
            return 400;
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
            return 1000;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            float v4;
            v4 = (float)(10 * skill->GetLevel() + 40);
            Player = skill->GetPlayer();
            Player->SetDecgp(v4);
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
    Skill1385Stub() : SkillStub(1385)
    {
        cls = 255;
        name = L"枭首";
        nativename = "枭首";
        icon = "枭首.dds";
        max_level = 10;
        type = 3;
        apcost = 0;
        arrowcost = 0;
        apgain = 0;
        cpgain = 5;
        attr = 5;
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
        allow_forms = 3;
        range.type = 0;
        doenchant = 1;
        dobless = 0;
        commoncooldown = 16;
        commoncooldowntime = 3000;
        effect = "无影.sgc";
        pre_skills.push_back(std::pair<ID, int>(0, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill1385Stub() {}
#ifdef _SKILL_SERVER
    float GetHitrate(Skill *skill) const
    {
        return 1.0;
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
        int v7;
        int T0;
        PlayerWrapper *v9;
        PlayerWrapper *v10;
        double v12;
        double v13;
        double v14;
        double Hp;
        double v16;
        double v17;
        float d;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        v3 = skill->GetVictim();
        v3->SetAmount(3.0);
        Player = skill->GetPlayer();
        if ( Player->GetIsplayer() )
        v17 = 0.25;
        else
        v17 = 1.0;
        v5 = skill->GetPlayer();
        Hp = (double)v5->GetHp();
        v6 = skill->GetPlayer();
        if ( Hp / (long double)v6->GetMaxhp() <= 0.3 )
        {
        v13 = (double)(0.3 * (double)skill->GetLevel()) + 3.0;
        T0 = skill->GetT0();
        if ( T0 <= skill->GetMagicdamage() )
        v12 = (double)skill->GetMagicdamage() * v13;
        else
        v12 = (double)skill->GetT0() * v13;
        v16 = v17 * v12;
        }
        else
        {
        v7 = skill->GetT0();
        if ( v7 <= skill->GetMagicdamage() )
        v14 = (long double)skill->GetMagicdamage() * v17;
        else
        v14 = (long double)skill->GetT0() * v17;
        v16 = v14;
        }
        d = v16;
        v9 = skill->GetVictim();
        v9->SetValue(d);
        v10 = skill->GetVictim();
        v10->SetMagichurt(1);
        return 1;
    }
#endif
#ifdef _SKILL_SERVER
    int GetAttackspeed(Skill *skill) const
    {
        return 20;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 20000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 1000;
    }
    float GetPraydistance(Skill *skill) const
    {
        return 30.0;
    }
    float GetAttackdistance(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_SERVER
    float GetEffectdistance(Skill *skill) const
    {
        return 45.0;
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
        return 10;
    }
#endif
    float GetGpcost(Skill *skill) const
    {
        return (long double)(5 * skill->GetLevel() + 20);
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
