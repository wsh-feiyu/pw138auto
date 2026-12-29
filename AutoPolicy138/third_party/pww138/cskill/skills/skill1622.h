#ifndef __CPPGEN_GNET_SKILL1622
#define __CPPGEN_GNET_SKILL1622
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1622 : public Skill
{
public:
    enum { SKILL_ID = 1622 };
    Skill1622() : Skill(SKILL_ID) {}
};
#endif
class Skill1622Stub : public SkillStub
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
            return 1201;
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
            return 2535;
        }
        void Calculate(Skill *skill) const
        {
            int Magicattack;
            int v3;
            PlayerWrapper *Player;
            float v5;
            float v6;
            int Level;
            if ( skill->GetLevel() > 9 )
            Level = 10;
            else
            Level = skill->GetLevel();
            v5 = (float)(360 * Level + 10 * Level * Level + 1000);
            skill->SetPlus(v5);
            Magicattack = skill->GetMagicattack();
            skill->SetFiredamage(Magicattack);
            v6 = (float)(360 * Level + 10 * Level * Level + 1000);
            skill->SetPlus(v6);
            v3 = skill->GetMagicattack();
            skill->SetDamage(v3);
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
    Skill1622Stub() : SkillStub(1622)
    {
        cls = 127;
        name = L"大闹天宫";
        nativename = "大闹天宫";
        icon = "大闹天宫.dds";
        max_level = 10;
        type = 1;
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
        auto_attack = 1;
        long_range = 0;
        restrict_corpse = 0;
        allow_forms = 1;
        range.type = 3;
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
    virtual ~Skill1622Stub() {}
#ifdef _SKILL_SERVER
    float GetHitrate(Skill *skill) const
    {
        return 1.0;
    }
#endif
#ifdef _SKILL_SERVER
    float GetTalent0(PlayerWrapper *player) const
    {
        return (long double)player->GetMagicattack();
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
        float v8;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        v3 = skill->GetVictim();
        v3->SetTime(10000.0);
        v4 = skill->GetVictim();
        v4->SetShowicon(0);
        v8 = (float)(6 * skill->GetT0());
        v5 = skill->GetVictim();
        v5->SetAmount(v8);
        v6 = skill->GetVictim();
        v6->SetBurning(1);
        return 1;
    }
#endif
#ifdef _SKILL_SERVER
    int GetAttackspeed(Skill *skill) const
    {
        return 32;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 10000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 2535;
    }
    float GetPraydistance(Skill *skill) const
    {
        return 12.0;
    }
    float GetAttackdistance(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_SERVER
    float GetEffectdistance(Skill *skill) const
    {
        return 27.0;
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
        return 15.0;
    }
};
}
#endif
