#ifndef __CPPGEN_GNET_SKILL1571
#define __CPPGEN_GNET_SKILL1571
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill1571 : public Skill
{
public:
    enum { SKILL_ID = 1571 };
    Skill1571() : Skill(SKILL_ID) {}
};
#endif
class Skill1571Stub : public SkillStub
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
            return 1667;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            float dec;
            dec = (long double)(18 * skill->GetLevel() + 46) * 0.2;
            Player = skill->GetPlayer();
            Player->SetDecmp(dec);
            v3 = skill->GetPlayer();
            v3->SetPray(1);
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
            return 1201;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            float dec;
            dec = (long double)(18 * skill->GetLevel() + 46) * 0.8;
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
    Skill1571Stub() : SkillStub(1571)
    {
        cls = 9;
        name = L"业罪之触";
        nativename = "业罪之触";
        icon = "业罪之触.dds";
        max_level = 10;
        type = 3;
        apcost = 10;
        arrowcost = 0;
        apgain = 0;
        attr = 3;
        rank = 3;
        eventflag = 0;
        time_type = 0;
        showorder = 1807;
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
        restrict_weapons.push_back(292);
        effect = "魅灵_勾魂摄魄.sgc";
        pre_skills.push_back(std::pair<ID, int>(1569, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill1571Stub() {}
#ifdef _SKILL_SERVER
    float GetHitrate(Skill *skill) const
    {
        return 1.0;
    }
#endif
#ifdef _SKILL_SERVER
    float GetTalent0(PlayerWrapper *player) const
    {
        return (long double)player->GetEng();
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
        int Eng;
        PlayerWrapper *v6;
        int v7;
        int T0;
        PlayerWrapper *v9;
        PlayerWrapper *v10;
        PlayerWrapper *v11;
        float d;
        int Level;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        v3 = skill->GetVictim();
        v3->SetAmount(1.0);
        Level = skill->GetLevel();
        Player = skill->GetPlayer();
        Eng = Player->GetEng();
        if ( Eng - skill->GetT0() <= 0 )
        {
        T0 = skill->GetT0();
        v9 = skill->GetPlayer();
        d = (float)(5 * (T0 - v9->GetEng()) * Level);
        }
        else
        {
        v6 = skill->GetPlayer();
        v7 = v6->GetEng();
        d = (float)(5 * (v7 - skill->GetT0()) * Level);
        }
        v10 = skill->GetVictim();
        v10->SetValue(d);
        v11 = skill->GetVictim();
        v11->SetMagichurt(1);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 14900, 21500, 30000, 41400, 56600, 76900, 104000, 142000, 192000, 327000 };
        return array[skill->GetLevel() - 1];
    }
#ifdef _SKILL_SERVER
    int GetAttackspeed(Skill *skill) const
    {
        return 2;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 10000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 1201;
    }
    float GetPraydistance(Skill *skill) const
    {
        PlayerWrapper *Player;
        Player = skill->GetPlayer();
        return Player->GetPrayrangeplus() + 20.0;
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 32, 37, 42, 47, 52, 57, 62, 67, 72, 77 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 19000, 28000, 39000, 54000, 75000, 100000, 140000, 190000, 260000, 440000 };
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
        return Player->GetPrayrangeplus() + 30.0;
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
        return 10;
    }
#endif
    float GetGpcost(Skill *skill) const
    {
        return 0.0;
    }
    float GetMpcost(Skill *skill) const
    {
        return (long double)(18 * skill->GetLevel() + 46);
    }
    float GetRadius(Skill *skill) const
    {
        return (long double)(skill->GetLevel() + 10);
    }
};
}
#endif
