#ifndef __CPPGEN_GNET_SKILL111
#define __CPPGEN_GNET_SKILL111
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill111 : public Skill
{
public:
    enum { SKILL_ID = 111 };
    Skill111() : Skill(SKILL_ID) {}
};
#endif
class Skill111Stub : public SkillStub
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
            dec = (long double)(5 * skill->GetLevel() + 24) * 0.2;
            Player = skill->GetPlayer();
            Player->SetDecmp(dec);
            v3 = skill->GetPlayer();
            v3->SetPray(1);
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
            return 2000;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            PlayerWrapper *v4;
            PlayerWrapper *v5;
            double Hp;
            float dec;
            float deca;
            dec = (long double)(5 * skill->GetLevel() + 24) * 0.8;
            Player = skill->GetPlayer();
            Player->SetDecmp(dec);
            v3 = skill->GetPlayer();
            Hp = (double)v3->GetHp();
            deca = ((long double)skill->GetLevel() * 0.01 + 0.74) * Hp;
            v4 = skill->GetPlayer();
            v4->SetHp(deca);
            v5 = skill->GetPlayer();
            v5->SetPerform(1);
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
    Skill111Stub() : SkillStub(111)
    {
        cls = 4;
        name = L"化血成魔";
        nativename = "化血成魔";
        icon = "化血成魔.dds";
        max_level = 10;
        type = 2;
        apcost = 0;
        arrowcost = 0;
        cpgain = 0;
        apgain = 10;
        attr = 0;
        rank = 3;
        eventflag = 0;
        time_type = 0;
        showorder = 1512;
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
        restrict_weapons.push_back(9);
        effect = "化血成魔.sgc";
        pre_skills.push_back(std::pair<ID, int>(82, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill111Stub() {}
#ifdef _SKILL_SERVER
    float GetHitrate(Skill *skill) const
    {
        return 3.3299999;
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
        float d;
        float da;
        Victim = skill->GetVictim();
        Victim->SetTime(600000.0);
        d = 0.26 - (long double)skill->GetLevel() * 0.01;
        v3 = skill->GetVictim();
        v3->SetRatio(d);
        v4 = skill->GetVictim();
        v4->SetShowicon(0);
        da = (long double)skill->GetLevel() * 0.1 + 1.0;
        v5 = skill->GetVictim();
        v5->SetAmount(da);
        v6 = skill->GetVictim();
        v6->SetDevilstate(1);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 9440, 13840, 19680, 27360, 37600, 51200, 69600, 94400, 128000, 191200 };
        return array[skill->GetLevel() - 1];
    }
#ifdef _SKILL_SERVER
    int GetAttackspeed(Skill *skill) const
    {
        return 10;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 15000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 2000;
    }
    float GetPraydistance(Skill *skill) const
    {
        return 0.0;
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 29, 34, 39, 44, 49, 54, 59, 64, 69, 74 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 12000, 17600, 25600, 36000, 49600, 68000, 96000, 128000, 168000, 256000 };
        return array[skill->GetLevel() - 1];
    }
    float GetAttackdistance(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_SERVER
    float GetEffectdistance(Skill *skill) const
    {
        return 5.0;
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
        return (long double)(5 * skill->GetLevel() + 24);
    }
    float GetRadius(Skill *skill) const
    {
        PlayerWrapper *Player;
        double v4;
        Player = skill->GetPlayer();
        v4 = Player->GetRange() + 2.0;
        return (long double)skill->GetLevel() * 0.3 + v4;
    }
#ifdef _SKILL_CLIENT
        int GetIntroduction (Skill * skill, wchar_t * buffer, int length, wchar_t * format) const
        {
            return _snwprintf (buffer, length, format,
                               skill->GetLevel (), 24 + 5 * skill->GetLevel (), 26 - skill->GetLevel (), 100 + 10 * skill->GetLevel ());

        }
#endif
};
}
#endif
