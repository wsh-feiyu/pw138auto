#ifndef __CPPGEN_GNET_SKILL240
#define __CPPGEN_GNET_SKILL240
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill240 : public Skill
{
public:
    enum { SKILL_ID = 240 };
    Skill240() : Skill(SKILL_ID) {}
};
#endif
class Skill240Stub : public SkillStub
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
            return 1500;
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
            return Mp > 20 * skill->GetLevel() + 340;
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
            int Attack;
            PlayerWrapper *v4;
            PlayerWrapper *v5;
            float v6;
            double v7;
            double v8;
            float p;
            float pa;
            v6 = (float)(20 * skill->GetLevel() + 340);
            Player = skill->GetPlayer();
            Player->SetDecmp(v6);
            v8 = (long double)skill->GetLevel() * 2.9;
            v7 = (long double)skill->GetLevel() * v8;
            p = (long double)skill->GetLevel() * 185.7 + v7 + 2438.6;
            skill->SetPlus(p);
            pa = (long double)skill->GetLevel() * 0.15 + 1.5;
            skill->SetRatio(pa);
            Attack = skill->GetAttack();
            skill->SetDamage(Attack);
            v4 = skill->GetPlayer();
            v4->SetCombat(1);
            v5 = skill->GetPlayer();
            v5->SetPerform(0);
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
    Skill240Stub() : SkillStub(240)
    {
        cls = 6;
        name = L"箭阵";
        nativename = "箭阵";
        icon = "箭阵.dds";
        max_level = 10;
        type = 1;
        apcost = 200;
        arrowcost = 3;
        apgain = 0;
        attr = 1;
        rank = 6;
        eventflag = 0;
        time_type = 2;
        showorder = 1307;
        allow_land = 1;
        allow_air = 1;
        allow_water = 1;
        allow_ride = 0;
        auto_attack = 0;
        long_range = 1;
        restrict_corpse = 0;
        allow_forms = 1;
        range.type = 3;
        doenchant = 0;
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        restrict_weapons.push_back(13);
        effect = "箭阵.sgc";
        pre_skills.push_back(std::pair<ID, int>(239, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
        statestub.push_back(new State4());
#endif
    }
    virtual ~Skill240Stub() {}
#ifdef _SKILL_SERVER
    float GetHitrate(Skill *skill) const
    {
        return (long double)skill->GetLevel() * 0.05 + 1.0;
    }
#endif
#ifdef _SKILL_SERVER
    bool TakeEffect(Skill *skill) const
    {
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 87000, 104000, 125000, 151000, 181000, 239000, 327000, 440000, 586000, 773000 };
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
        return 30000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return -1;
    }
    float GetPraydistance(Skill *skill) const
    {
        PlayerWrapper *Player;
        Player = skill->GetPlayer();
        return Player->GetRange();
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 59, 62, 65, 68, 71, 74, 77, 80, 83, 86 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 120000, 140000, 170000, 200000, 240000, 320000, 440000, 590000, 790000, 1050000 };
        return array[skill->GetLevel() - 1];
    }
    float GetAttackdistance(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_SERVER
    float GetEffectdistance(Skill *skill) const
    {
        PlayerWrapper *Player;
        Player = skill->GetPlayer();
        return Player->GetRange() + 10.0;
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
        return 800 * skill->GetLevel();
    }
#endif
    float GetGpcost(Skill *skill) const
    {
        return 0.0;
    }
    float GetMpcost(Skill *skill) const
    {
        return (long double)(20 * skill->GetLevel() + 340);
    }
    float GetRadius(Skill *skill) const
    {
        return (long double)skill->GetLevel() * 0.4 + 8.0;
    }
#ifdef _SKILL_CLIENT
    int GetIntroduction (Skill * skill, wchar_t * buffer, int length, wchar_t * format) const
        {
            return _snwprintf (buffer, length, format,
                               skill->GetLevel (),
                               340 + 20 * skill->GetLevel (),
                               340 + 20 * skill->GetLevel (),
                               8 + 0.4 * skill->GetLevel (),
                               100 + 10 * skill->GetLevel (), 2.9 * skill->GetLevel () * skill->GetLevel () + 185.7 * skill->GetLevel () + 2438.6);

        }
#endif
};
}
#endif
