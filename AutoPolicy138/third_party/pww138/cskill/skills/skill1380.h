#ifndef __CPPGEN_GNET_SKILL1380
#define __CPPGEN_GNET_SKILL1380
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1380 : public Skill
{
public:
    enum { SKILL_ID = 1380 };
    Skill1380() : Skill(SKILL_ID) {}
};
#endif
class Skill1380Stub : public SkillStub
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
            PlayerWrapper *v4;
            float v5;
            v5 = (float)(20 * skill->GetLevel() + 80);
            Player = skill->GetPlayer();
            Player->SetDecgp(v5);
            v3 = skill->GetPlayer();
            v3->SetDeccp(100.0);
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
    Skill1380Stub() : SkillStub(1380)
    {
        cls = 255;
        name = L"暴走";
        nativename = "暴走";
        icon = "暴走.dds";
        max_level = 10;
        type = 3;
        apcost = 0;
        arrowcost = 0;
        apgain = 0;
        cpgain = 0;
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
        range.type = 2;
        doenchant = 1;
        dobless = 0;
        commoncooldown = 16;
        commoncooldowntime = 15000;
        effect = "凤舞.sgc";
        pre_skills.push_back(std::pair<ID, int>(0, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill1380Stub() {}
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
    float GetTalent1(PlayerWrapper *player) const
    {
        int v2;
        v2 = 100 * player->GetHp();
        return (long double)(v2 / player->GetMaxhp());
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
        int T0;
        PlayerWrapper *Player;
        PlayerWrapper *v6;
        PlayerWrapper *v7;
        double v9;
        double v10;
        double v11;
        double v12;
        float d;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        v3 = skill->GetVictim();
        v3->SetAmount(3.0);
        v10 = (double)(0.04 * (double)skill->GetLevel()) + 0.3;
        if ( skill->GetT1() <= 19 )
        v11 = (double)(8.0 * v10) + 1.0;
        else
        v11 = (double)(10.0 - (long double)skill->GetT1() * 0.1) * v10 + 1.0;
        T0 = skill->GetT0();
        if ( T0 <= skill->GetMagicdamage() )
        v12 = (long double)skill->GetMagicdamage() * v11;
        else
        v12 = (long double)skill->GetT0() * v11;
        Player = skill->GetPlayer();
        if ( Player->GetIsplayer() )
        v9 = 0.25 * v12;
        else
        v9 = v12;
        d = v9;
        v6 = skill->GetVictim();
        v6->SetValue(d);
        v7 = skill->GetVictim();
        v7->SetMagichurt(1);
        return 1;
    }
#endif
#ifdef _SKILL_SERVER
    int GetAttackspeed(Skill *skill) const
    {
        return 30;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 180000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 1000;
    }
    float GetPraydistance(Skill *skill) const
    {
        return 15.0;
    }
    float GetAttackdistance(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_SERVER
    float GetEffectdistance(Skill *skill) const
    {
        return 25.0;
    }
#endif
    float GetAngle(Skill *skill) const
    {
        return 1.0;
    }
    float GetCpcost(Skill *skill) const
    {
        return 100.0;
    }
#ifdef _SKILL_SERVER
    int GetEnmity(Skill *skill) const
    {
        return 10;
    }
#endif
    float GetGpcost(Skill *skill) const
    {
        return (long double)(20 * skill->GetLevel() + 80);
    }
    float GetMpcost(Skill *skill) const
    {
        return 0.0;
    }
    float GetRadius(Skill *skill) const
    {
        return 25.0;
    }
};
}
#endif
