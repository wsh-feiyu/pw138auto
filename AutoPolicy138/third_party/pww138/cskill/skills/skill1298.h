#ifndef __CPPGEN_GNET_SKILL1298
#define __CPPGEN_GNET_SKILL1298
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1298 : public Skill
{
public:
    enum { SKILL_ID = 1298 };
    Skill1298() : Skill(SKILL_ID) {}
};
#endif
class Skill1298Stub : public SkillStub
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
            PlayerWrapper *v3;
            float dec;
            dec = (long double)(26 * skill->GetLevel() + 421) * 0.2;
            Player = skill->GetPlayer();
            Player->SetDecmp(dec);
            v3 = skill->GetPlayer();
            v3->SetPray(1);
        }
        bool Interrupt(Skill *skill) const
        {
            return skill->GetRand() <= 4;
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
            int Magicattack;
            int v4;
            PlayerWrapper *v5;
            float v6;
            float v7;
            float dec;
            float deca;
            float decb;
            dec = (long double)(26 * skill->GetLevel() + 421) * 0.8;
            Player = skill->GetPlayer();
            Player->SetDecmp(dec);
            deca = (long double)skill->GetLevel() * 0.1 + 1.0;
            skill->SetRatio(deca);
            v6 = (float)(252 * skill->GetLevel() + 5865);
            skill->SetPlus(v6);
            Magicattack = skill->GetMagicattack();
            skill->SetWaterdamage(Magicattack);
            decb = (long double)skill->GetLevel() * 0.1 + 1.0;
            skill->SetRatio(decb);
            v7 = (float)(252 * skill->GetLevel() + 5865);
            skill->SetPlus(v7);
            v4 = skill->GetMagicattack();
            skill->SetGolddamage(v4);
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
    Skill1298Stub() : SkillStub(1298)
    {
        cls = 2;
        name = L"狂·抽刀断水";
        nativename = "狂·抽刀断水";
        icon = "狂-抽刀断水.dds";
        max_level = 10;
        type = 1;
        apcost = 50;
        arrowcost = 0;
        apgain = 0;
        attr = 4;
        rank = 32;
        eventflag = 0;
        time_type = 0;
        showorder = 1830;
        allow_land = 1;
        allow_air = 1;
        allow_water = 1;
        allow_ride = 0;
        auto_attack = 0;
        long_range = 0;
        restrict_corpse = 0;
        allow_forms = 1;
        range.type = 3;
        doenchant = 1;
        dobless = 1;
        commoncooldown = 0;
        commoncooldowntime = 0;
        restrict_weapons.push_back(21527);
        effect = "巫师_结晶之光.sgc";
        pre_skills.push_back(std::pair<ID, int>(1292, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill1298Stub() {}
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
        double Golddamage;
        float d;
        float da;
        d = (long double)(2 * skill->GetLevel()) + 50.0;
        Victim = skill->GetVictim();
        Victim->SetProbability(d);
        v3 = skill->GetVictim();
        v3->SetTime(15000.0);
        v4 = skill->GetVictim();
        v4->SetShowicon(0);
        Golddamage = (double)skill->GetGolddamage();
        da = ((long double)skill->GetLevel() * 0.02 + 0.2) * Golddamage;
        v5 = skill->GetVictim();
        v5->SetAmount(da);
        v6 = skill->GetVictim();
        v6->SetThunder(1);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 8500000, 21753352, 24679536, 29521614, 35100720, 39781344, 49856384, 56468882, 67438493, 80060646 };
        return array[skill->GetLevel() - 1];
    }
#ifdef _SKILL_SERVER
    int GetAttackspeed(Skill *skill) const
    {
        return 7;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 30000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 1000;
    }
    float GetPraydistance(Skill *skill) const
    {
        return (long double)(skill->GetLevel() + 20);
    }
    int GetRequiredItem(Skill *skill) const
    {
        static const int array[10] = { 23191, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 100, 102, 104, 106, 108, 110, 112, 114, 116, 118 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 8500000, 21753352, 24679536, 29521614, 35100720, 39781344, 49856384, 56468882, 67438493, 80060646 };
        return array[skill->GetLevel() - 1];
    }
    float GetAttackdistance(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_SERVER
    float GetEffectdistance(Skill *skill) const
    {
        return (long double)(skill->GetLevel() + 30);
    }
#endif
#ifdef _SKILL_SERVER
    bool BlessMe(Skill *skill) const
    {
        PlayerWrapper *Victim;
        PlayerWrapper *v3;
        PlayerWrapper *v4;
        PlayerWrapper *v5;
        PlayerWrapper *v6;
        float v8;
        float v9;
        Victim = skill->GetVictim();
        Victim->SetProbability(20.0);
        v8 = (float)(1000 * skill->GetLevel() + 5000);
        v3 = skill->GetVictim();
        v3->SetTime(v8);
        v4 = skill->GetVictim();
        v4->SetShowicon(0);
        v9 = (float)(skill->GetLevel() + 5);
        v5 = skill->GetVictim();
        v5->SetValue(v9);
        v6 = skill->GetVictim();
        v6->SetIncsmite(1);
        return 1;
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
        return 200;
    }
#endif
    float GetGpcost(Skill *skill) const
    {
        return 0.0;
    }
    float GetMpcost(Skill *skill) const
    {
        return (long double)(26 * skill->GetLevel() + 421);
    }
    float GetRadius(Skill *skill) const
    {
        return 10.0;
    }
};
}
#endif
