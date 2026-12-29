#ifndef __CPPGEN_GNET_SKILL1051
#define __CPPGEN_GNET_SKILL1051
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1051 : public Skill
{
public:
    enum { SKILL_ID = 1051 };
    Skill1051() : Skill(SKILL_ID) {}
};
#endif
class Skill1051Stub : public SkillStub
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
            return 0;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            float v4;
            v4 = (float)(14 * skill->GetLevel() + 68);
            Player = skill->GetPlayer();
            Player->SetDecmp(v4);
            v3 = skill->GetPlayer();
            v3->SetPerform(1);
        }
        bool Interrupt(Skill *skill) const
        {
            return 0;
        }
    };
#endif
    Skill1051Stub() : SkillStub(1051)
    {
        cls = 5;
        name = L"幽冥化魔";
        nativename = "幽冥化魔";
        icon = "幽冥化魔.dds";
        max_level = 10;
        type = 2;
        apcost = 50;
        arrowcost = 0;
        apgain = 0;
        attr = 1;
        rank = 5;
        eventflag = 0;
        time_type = 1;
        showorder = 1723;
        allow_land = 1;
        allow_air = 1;
        allow_water = 1;
        allow_ride = 0;
        auto_attack = 0;
        long_range = 0;
        restrict_corpse = 0;
        allow_forms = 1;
        range.type = 5;
        doenchant = 1;
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        restrict_weapons.push_back(21484);
        restrict_weapons.push_back(0);
        effect = "刺客_暴伤.sgc";
        pre_skills.push_back(std::pair<ID, int>(1041, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
#endif
    }
    virtual ~Skill1051Stub() {}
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
        float Level;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        v3 = skill->GetVictim();
        v3->SetTime(20000.0);
        v4 = skill->GetVictim();
        v4->SetShowicon(0);
        Level = (float)skill->GetLevel();
        v5 = skill->GetVictim();
        v5->SetValue(Level);
        v6 = skill->GetVictim();
        v6->SetIncsmite(1);
        v7 = skill->GetVictim();
        v7->SetClearinvisible(1);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 47000, 60200, 76900, 98300, 125000, 160000, 215000, 327000, 484000, 705000 };
        return array[skill->GetLevel() - 1];
    }
#ifdef _SKILL_SERVER
    int GetAttackspeed(Skill *skill) const
    {
        return 0;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 90000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 0;
    }
    float GetPraydistance(Skill *skill) const
    {
        return 0.0;
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 49, 53, 57, 61, 65, 69, 73, 77, 81, 85 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 62000, 80000, 100000, 130000, 170000, 210000, 290000, 440000, 650000, 950000 };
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
        return (long double)(14 * skill->GetLevel() + 68);
    }
    float GetRadius(Skill *skill) const
    {
        return 0.0;
    }
};
}
#endif
