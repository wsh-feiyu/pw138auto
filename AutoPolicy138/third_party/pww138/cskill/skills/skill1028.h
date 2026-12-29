#ifndef __CPPGEN_GNET_SKILL1028
#define __CPPGEN_GNET_SKILL1028
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1028 : public Skill
{
public:
    enum { SKILL_ID = 1028 };
    Skill1028() : Skill(SKILL_ID) {}
};
#endif
class Skill1028Stub : public SkillStub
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
            v4 = (float)(10 * skill->GetLevel() + 24);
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
    Skill1028Stub() : SkillStub(1028)
    {
        cls = 5;
        name = L"神行太保";
        nativename = "神行太保";
        icon = "神行太保.dds";
        max_level = 10;
        type = 2;
        apcost = 50;
        arrowcost = 0;
        apgain = 0;
        attr = 1;
        rank = 1;
        eventflag = 0;
        time_type = 1;
        showorder = 1706;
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
        restrict_weapons.push_back(0);
        restrict_weapons.push_back(21484);
        effect = "刺客_加速.sgc";
        pre_skills.push_back(std::pair<ID, int>(0, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
#endif
    }
    virtual ~Skill1028Stub() {}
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
        float d;
        Victim = skill->GetVictim();
        Victim->SetTime(15000.0);
        v3 = skill->GetVictim();
        v3->SetShowicon(0);
        v4 = skill->GetVictim();
        v4->SetFreemove(1);
        v5 = skill->GetVictim();
        v5->SetProbability(100.0);
        v6 = skill->GetVictim();
        v6->SetTime(15000.0);
        d = (long double)skill->GetLevel() * 0.04 + 0.4;
        v7 = skill->GetVictim();
        v7->SetRatio(d);
        v8 = skill->GetVictim();
        v8->SetShowicon(0);
        v9 = skill->GetVictim();
        v9->SetSpeedup(1);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 3200, 5800, 9200, 13900, 20000, 28100, 38900, 53200, 72400, 98300 };
        return array[skill->GetLevel() - 1];
    }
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
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 16, 21, 26, 31, 36, 41, 46, 51, 56, 61 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 3800, 7000, 12000, 18000, 26000, 37000, 51000, 70000, 96000, 130000 };
        return array[skill->GetLevel() - 1];
    }
    float GetAttackdistance(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_SERVER
    float GetEffectdistance(Skill *skill) const
    {
        return 40.0;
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
        return (long double)(10 * skill->GetLevel() + 24);
    }
    float GetRadius(Skill *skill) const
    {
        return 30.0;
    }
};
}
#endif
