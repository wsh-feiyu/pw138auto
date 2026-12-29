#ifndef __CPPGEN_GNET_SKILL874
#define __CPPGEN_GNET_SKILL874
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill874 : public Skill
{
public:
    enum { SKILL_ID = 874 };
    Skill874() : Skill(SKILL_ID) {}
};
#endif
class Skill874Stub : public SkillStub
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
            Player = skill->GetPlayer();
            Player->SetDecmp(100.0);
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
            return 1300;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            int Attack;
            PlayerWrapper *v5;
            int temp;
            Player = skill->GetPlayer();
            temp = 5 * (Player->GetMaxhp() / 10);
            v3 = skill->GetPlayer();
            v3->SetDecmp(700.0);
            Attack = skill->GetAttack();
            skill->SetWooddamage(temp + Attack);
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
    Skill874Stub() : SkillStub(874)
    {
        cls = 3;
        name = L"化石咒";
        nativename = "化石咒";
        icon = "化石咒.dds";
        max_level = 1;
        type = 1;
        apcost = 100;
        arrowcost = 0;
        cpgain = 0;
        apgain = 0;
        attr = 1;
        rank = 22;
        eventflag = 0;
        time_type = 0;
        showorder = 2455;
        allow_land = 1;
        allow_air = 1;
        allow_water = 1;
        allow_ride = 0;
        auto_attack = 0;
        long_range = 1;
        restrict_corpse = 0;
        allow_forms = 2;
        range.type = 0;
        doenchant = 1;
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        restrict_weapons.push_back(292);
        restrict_weapons.push_back(0);
        effect = "1绞杀.sgc";
        pre_skills.push_back(std::pair<ID, int>(0, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
        statestub.push_back(new State2());
        statestub.push_back(new State3());
#endif
    }
    virtual ~Skill874Stub() {}
#ifdef _SKILL_SERVER
    float GetHitrate(Skill *skill) const
    {
        return 3.0;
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
        PlayerWrapper *v10;
        PlayerWrapper *v11;
        PlayerWrapper *v12;
        PlayerWrapper *v13;
        PlayerWrapper *v14;
        PlayerWrapper *v15;
        PlayerWrapper *v16;
        PlayerWrapper *v17;
        PlayerWrapper *v18;
        PlayerWrapper *v19;
        PlayerWrapper *v20;
        PlayerWrapper *v21;
        Victim = skill->GetVictim();
        Victim->SetProbability(100.0);
        v3 = skill->GetVictim();
        v3->SetTime(15000.0);
        v4 = skill->GetVictim();
        v4->SetRatio(2.0);
        v5 = skill->GetVictim();
        v5->SetShowicon(0);
        v6 = skill->GetVictim();
        v6->SetIncdefence(1);
        v7 = skill->GetVictim();
        v7->SetProbability(100.0);
        v8 = skill->GetVictim();
        v8->SetTime(15000.0);
        v9 = skill->GetVictim();
        v9->SetRatio(2.0);
        v10 = skill->GetVictim();
        v10->SetShowicon(0);
        v11 = skill->GetVictim();
        v11->SetIncresist(1);
        v12 = skill->GetVictim();
        v12->SetProbability(100.0);
        v13 = skill->GetVictim();
        v13->SetTime(15000.0);
        v14 = skill->GetVictim();
        v14->SetRatio(1.0);
        v15 = skill->GetVictim();
        v15->SetShowicon(0);
        v16 = skill->GetVictim();
        v16->SetSlowattack(1);
        v17 = skill->GetVictim();
        v17->SetProbability(100.0);
        v18 = skill->GetVictim();
        v18->SetTime(15000.0);
        v19 = skill->GetVictim();
        v19->SetRatio(3.0);
        v20 = skill->GetVictim();
        v20->SetShowicon(0);
        v21 = skill->GetVictim();
        v21->SetDecaccuracy(1);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 4000000, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
#ifdef _SKILL_SERVER
    int GetAttackspeed(Skill *skill) const
    {
        return 20;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 600000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 1300;
    }
    float GetPraydistance(Skill *skill) const
    {
        return 10.0;
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 100, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
    float GetAttackdistance(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_SERVER
    float GetEffectdistance(Skill *skill) const
    {
        return 15.0;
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
        return 800.0;
    }
    float GetRadius(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_CLIENT
        int GetIntroduction (Skill * skill, wchar_t * buffer, int length, wchar_t * format) const
        {
            return _snwprintf (buffer, length, format);
        }
#endif
};
}
#endif
