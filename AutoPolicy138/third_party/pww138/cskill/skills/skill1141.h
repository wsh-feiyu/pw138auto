#ifndef __CPPGEN_GNET_SKILL1141
#define __CPPGEN_GNET_SKILL1141
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1141 : public Skill
{
public:
    enum { SKILL_ID = 1141 };
    Skill1141() : Skill(SKILL_ID) {}
};
#endif
class Skill1141Stub : public SkillStub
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
            return 2000;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            float dec;
            dec = (long double)(20 * skill->GetLevel() + 58) * 0.2;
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
            return 1000;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            int Magicattack;
            PlayerWrapper *v4;
            float dec;
            dec = (long double)(20 * skill->GetLevel() + 58) * 0.8;
            Player = skill->GetPlayer();
            Player->SetDecmp(dec);
            skill->SetRatio(0.0);
            skill->SetPlus(0.0);
            Magicattack = skill->GetMagicattack();
            skill->SetWooddamage(Magicattack);
            v4 = skill->GetPlayer();
            v4->SetPerform(1);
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
    Skill1141Stub() : SkillStub(1141)
    {
        cls = 2;
        name = L"无相无我";
        nativename = "无相无我";
        icon = "无相无我.dds";
        max_level = 10;
        type = 1;
        apcost = 90;
        arrowcost = 0;
        apgain = 0;
        attr = 3;
        rank = 2;
        eventflag = 0;
        time_type = 0;
        showorder = 1811;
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
        effect = "巫师_敌法.sgc";
        pre_skills.push_back(std::pair<ID, int>(1137, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill1141Stub() {}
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
        PlayerWrapper *Player;
        PlayerWrapper *v6;
        PlayerWrapper *v7;
        double Maxhp;
        double v10;
        float d;
        float da;
        float db;
        Victim = skill->GetVictim();
        Victim->SetTime(15000.0);
        d = (long double)skill->GetLevel() * 0.01 + 0.05;
        v3 = skill->GetVictim();
        v3->SetRatio(d);
        v10 = (long double)skill->GetLevel() * 0.05 + 0.5;
        da = (long double)skill->GetT0() * v10;
        v4 = skill->GetVictim();
        v4->SetAmount(da);
        Player = skill->GetPlayer();
        Maxhp = (double)Player->GetMaxhp();
        db = ((long double)skill->GetLevel() * 0.02 + 0.1) * Maxhp;
        v6 = skill->GetVictim();
        v6->SetValue(db);
        v7 = skill->GetVictim();
        v7->SetPainsoul(1);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 9200, 13900, 20000, 28100, 38900, 53200, 72400, 98300, 133000, 181000 };
        return array[skill->GetLevel() - 1];
    }
#ifdef _SKILL_SERVER
    int GetAttackspeed(Skill *skill) const
    {
        return 6;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 60000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 1000;
    }
    float GetPraydistance(Skill *skill) const
    {
        return (long double)skill->GetLevel() * 0.9 + 19.5;
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 26, 31, 36, 41, 46, 51, 56, 61, 66, 71 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 12000, 18000, 26000, 37000, 51000, 70000, 96000, 130000, 180000, 240000 };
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
        return 100;
    }
#endif
    float GetGpcost(Skill *skill) const
    {
        return 0.0;
    }
    float GetMpcost(Skill *skill) const
    {
        return (long double)(20 * skill->GetLevel() + 58);
    }
    float GetRadius(Skill *skill) const
    {
        return 0.0;
    }
};
}
#endif
