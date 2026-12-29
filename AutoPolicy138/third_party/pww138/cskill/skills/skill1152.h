#ifndef __CPPGEN_GNET_SKILL1152
#define __CPPGEN_GNET_SKILL1152
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1152 : public Skill
{
public:
    enum { SKILL_ID = 1152 };
    Skill1152() : Skill(SKILL_ID) {}
};
#endif
class Skill1152Stub : public SkillStub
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
            return 1000;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            float dec;
            dec = (long double)(33 * skill->GetLevel() + 140) * 0.2;
            Player = skill->GetPlayer();
            Player->SetDecmp(dec);
            v3 = skill->GetPlayer();
            v3->SetPray(1);
        }
        bool Interrupt(Skill *skill) const
        {
            int Rand;
            Rand = skill->GetRand();
            return Rand < 25 - 5 * skill->GetLevel();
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
            return 1200;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            float dec;
            dec = (long double)(33 * skill->GetLevel() + 140) * 0.8;
            Player = skill->GetPlayer();
            Player->SetDecmp(dec);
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
    Skill1152Stub() : SkillStub(1152)
    {
        cls = 2;
        name = L"潮汐祝福";
        nativename = "潮汐祝福";
        icon = "潮汐祝福.dds";
        max_level = 10;
        type = 2;
        apcost = 30;
        arrowcost = 0;
        apgain = 0;
        attr = 4;
        rank = 4;
        eventflag = 0;
        time_type = 0;
        showorder = 1822;
        allow_land = 1;
        allow_air = 1;
        allow_water = 1;
        allow_ride = 0;
        auto_attack = 0;
        long_range = 0;
        restrict_corpse = 0;
        allow_forms = 1;
        range.type = 0;
        doenchant = 1;
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        restrict_weapons.push_back(21527);
        effect = "治愈.sgc";
        pre_skills.push_back(std::pair<ID, int>(1151, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill1152Stub() {}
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
        float v8;
        float d;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        v8 = (float)(1000 * skill->GetLevel() + 20000);
        v3 = skill->GetVictim();
        v3->SetTime(v8);
        d = (long double)skill->GetLevel() * 0.01 + 0.15;
        v4 = skill->GetVictim();
        v4->SetRatio(d);
        v5 = skill->GetVictim();
        v5->SetAmount(0.0);
        v6 = skill->GetVictim();
        v6->SetIncheal(1);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 30000, 38900, 50000, 64000, 81800, 104000, 133000, 170000, 239000, 361000 };
        return array[skill->GetLevel() - 1];
    }
    int GetCoolingtime(Skill *skill) const
    {
        return 90000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 1200;
    }
    float GetPraydistance(Skill *skill) const
    {
        return (long double)skill->GetLevel() * 0.9 + 19.5;
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 42, 46, 50, 54, 58, 62, 66, 70, 74, 78 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 39000, 51000, 66000, 85000, 110000, 140000, 180000, 230000, 320000, 490000 };
        return array[skill->GetLevel() - 1];
    }
    float GetAttackdistance(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_SERVER
    float GetEffectdistance(Skill *skill) const
    {
        return (long double)skill->GetLevel() * 0.9 + 25.0;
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
        return (long double)(33 * skill->GetLevel() + 140);
    }
    float GetRadius(Skill *skill) const
    {
        return 0.0;
    }
};
}
#endif
