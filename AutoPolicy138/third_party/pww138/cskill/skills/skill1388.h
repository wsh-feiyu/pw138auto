#ifndef __CPPGEN_GNET_SKILL1388
#define __CPPGEN_GNET_SKILL1388
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1388 : public Skill
{
public:
    enum { SKILL_ID = 1388 };
    Skill1388() : Skill(SKILL_ID) {}
};
#endif
class Skill1388Stub : public SkillStub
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
#endif
    Skill1388Stub() : SkillStub(1388)
    {
        cls = 255;
        name = L"破釜";
        nativename = "破釜";
        icon = "破釜.dds";
        max_level = 10;
        type = 2;
        apcost = 0;
        arrowcost = 0;
        apgain = 0;
        cpgain = 0;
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
        commoncooldowntime = 15000;
        effect = "";
        pre_skills.push_back(std::pair<ID, int>(0, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
#endif
    }
    virtual ~Skill1388Stub() {}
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
        PlayerWrapper *Player;
        PlayerWrapper *v5;
        PlayerWrapper *v6;
        PlayerWrapper *v7;
        double v9;
        float d;
        float da;
        Victim = skill->GetVictim();
        Victim->SetTime(6000.0);
        d = (long double)skill->GetLevel() * 0.07000000000000001 + 0.29;
        v3 = skill->GetVictim();
        v3->SetRatio(d);
        v9 = (long double)skill->GetLevel() * 0.07000000000000001 + 0.3;
        Player = skill->GetPlayer();
        da = (long double)Player->GetMaxhp() * v9;
        v5 = skill->GetVictim();
        v5->SetAmount(da);
        v6 = skill->GetVictim();
        v6->SetValue(0.0);
        v7 = skill->GetVictim();
        v7->SetSpiritbless(1);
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
        return 180000;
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
        return 100.0;
    }
#ifdef _SKILL_SERVER
    int GetEnmity(Skill *skill) const
    {
        return 0;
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
        return 0.0;
    }
};
}
#endif
