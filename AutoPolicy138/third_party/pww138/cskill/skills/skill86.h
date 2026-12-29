#ifndef __CPPGEN_GNET_SKILL86
#define __CPPGEN_GNET_SKILL86
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill86 : public Skill
{
public:
    enum { SKILL_ID = 86 };
    Skill86() : Skill(SKILL_ID) {}
};
#endif
class Skill86Stub : public SkillStub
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
            return 200;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            Player = skill->GetPlayer();
            Player->SetPerform(2);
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
            PlayerWrapper *Player;
            int Mp;
            Player = skill->GetPlayer();
            Mp = Player->GetMp();
            return Mp > 15 * skill->GetLevel() + 72;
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
            return 2800;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            int Level;
            int Magicattack;
            PlayerWrapper *v5;
            PlayerWrapper *v6;
            float v7;
            double v8;
            float p;
            v7 = (float)(15 * skill->GetLevel() + 72);
            Player = skill->GetPlayer();
            Player->SetDecmp(v7);
            Level = skill->GetLevel();
            v8 = (double)(10 * skill->GetLevel() * Level);
            p = (long double)skill->GetLevel() * 249.2 + v8 + 966.2;
            skill->SetPlus(p);
            skill->SetRatio(0.0);
            Magicattack = skill->GetMagicattack();
            skill->SetFiredamage(Magicattack);
            v5 = skill->GetPlayer();
            v5->SetCombat(1);
            v6 = skill->GetPlayer();
            v6->SetPerform(0);
        }
        bool Interrupt(Skill *skill) const
        {
            return 0;
        }
    };
    class State4 : public SkillStub::State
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
    Skill86Stub() : SkillStub(86)
    {
        cls = 1;
        name = L"炙炎阵";
        nativename = "炙炎阵";
        icon = "炙炎阵.dds";
        max_level = 10;
        type = 1;
        apcost = 100;
        arrowcost = 0;
        apgain = 0;
        attr = 5;
        rank = 3;
        eventflag = 0;
        time_type = 2;
        showorder = 1205;
        allow_land = 1;
        allow_air = 1;
        allow_water = 1;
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
        restrict_weapons.push_back(292);
        restrict_weapons.push_back(0);
        effect = "炙炎阵.sgc";
        pre_skills.push_back(std::pair<ID, int>(85, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
        statestub.push_back(new State4());
#endif
    }
    virtual ~Skill86Stub() {}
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
        float d;
        d = (float)skill->GetT2();
        Victim = skill->GetVictim();
        Victim->SetProbability(d);
        v3 = skill->GetVictim();
        v3->SetAmount(3.0);
        v7 = (float)(10 * skill->GetT2());
        v4 = skill->GetVictim();
        v4->SetValue(v7);
        v5 = skill->GetVictim();
        v5->SetMagichurt(1);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 11800, 17300, 24600, 34200, 47000, 64000, 87000, 118000, 160000, 239000 };
        return array[skill->GetLevel() - 1];
    }
#ifdef _SKILL_SERVER
    int GetAttackspeed(Skill *skill) const
    {
        return 30;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 15000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return -1;
    }
    float GetPraydistance(Skill *skill) const
    {
        return 6.0;
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 29, 34, 39, 44, 49, 54, 59, 64, 69, 74 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 15000, 22000, 32000, 45000, 62000, 85000, 120000, 160000, 210000, 320000 };
        return array[skill->GetLevel() - 1];
    }
    float GetAttackdistance(Skill *skill) const
    {
        return (long double)skill->GetLevel() * 0.3 + 4.0;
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
        return 0.0;
    }
#ifdef _SKILL_SERVER
    int GetEnmity(Skill *skill) const
    {
        return 600 * skill->GetLevel() + 2000;
    }
#endif
    float GetGpcost(Skill *skill) const
    {
        return 0.0;
    }
    float GetMpcost(Skill *skill) const
    {
        return (long double)(15 * skill->GetLevel() + 72);
    }
    float GetRadius(Skill *skill) const
    {
        return 12.0;
    }
};
}
#endif
