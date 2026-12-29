#ifndef __CPPGEN_GNET_SKILL1392
#define __CPPGEN_GNET_SKILL1392
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1392 : public Skill
{
public:
    enum { SKILL_ID = 1392 };
    Skill1392() : Skill(SKILL_ID) {}
};
#endif
class Skill1392Stub : public SkillStub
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
            return 0;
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
#endif
    Skill1392Stub() : SkillStub(1392)
    {
        cls = 255;
        name = L"无欲";
        nativename = "无欲";
        icon = "无欲.dds";
        max_level = 10;
        type = 2;
        apcost = 0;
        arrowcost = 0;
        apgain = 0;
        cpgain = 10;
        attr = 6;
        rank = 0;
        eventflag = 0;
        time_type = 1;
        showorder = 0;
        allow_land = 1;
        allow_air = 1;
        allow_water = 1;
        allow_ride = 0;
        auto_attack = 0;
        long_range = 0;
        restrict_corpse = 0;
        allow_forms = 3;
        range.type = 5;
        doenchant = 1;
        dobless = 0;
        commoncooldown = 16;
        commoncooldowntime = 3000;
        effect = "";
        pre_skills.push_back(std::pair<ID, int>(0, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
#endif
    }
    virtual ~Skill1392Stub() {}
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
        float v7;
        float v8;
        float d;
        v7 = (float)(500 * skill->GetLevel() + 4000);
        Victim = skill->GetVictim();
        Victim->SetTime(v7);
        if ( skill->GetLevel() <= 4 )
        {
        d = 1.0;
        }
        else
        {
        if ( skill->GetLevel() > 8 )
        v8 = 3.0;
        else
        v8 = 2.0;
        d = v8;
        }
        v3 = skill->GetVictim();
        v3->SetAmount(d);
        v4 = skill->GetVictim();
        v4->SetValue(0.0);
        v5 = skill->GetVictim();
        v5->SetCleardebuff4(1);
        return 1;
    }
#endif
#ifdef _SKILL_SERVER
    int GetAttackspeed(Skill *skill) const
    {
        return 1;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 60000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 0;
    }
    float GetPraydistance(Skill *skill) const
    {
        return 0.0;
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
        return (long double)(10 * skill->GetLevel() + 40);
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
