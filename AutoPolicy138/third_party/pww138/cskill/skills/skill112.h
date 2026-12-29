#ifndef __CPPGEN_GNET_SKILL112
#define __CPPGEN_GNET_SKILL112
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill112 : public Skill
{
public:
    enum { SKILL_ID = 112 };
    Skill112() : Skill(SKILL_ID) {}
};
#endif
class Skill112Stub : public SkillStub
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
            return 0;
        }
        void Calculate(Skill *skill) const
        {
            PlayerWrapper *Player;
            PlayerWrapper *v3;
            float v4;
            v4 = (float)(20 * skill->GetLevel());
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
    Skill112Stub() : SkillStub(112)
    {
        cls = 4;
        name = L"白虎变";
        nativename = "白虎变";
        icon = "白虎变.dds";
        max_level = 3;
        type = 2;
        apcost = 0;
        arrowcost = 0;
        cpgain = 0;
        apgain = 0;
        attr = 0;
        rank = 1;
        eventflag = 0;
        time_type = 1;
        showorder = 1514;
        allow_land = 1;
        allow_air = 1;
        allow_water = 1;
        allow_ride = 0;
        auto_attack = 0;
        long_range = 0;
        restrict_corpse = 0;
        allow_forms = 3;
        range.type = 5;
        doenchant = 1;
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        restrict_weapons.push_back(9);
        restrict_weapons.push_back(0);
        effect = "白虎变.sgc";
        pre_skills.push_back(std::pair<ID, int>(0, 1));
#ifdef _SKILL_SERVER
        statestub.push_back(new State1());
#endif
    }
    virtual ~Skill112Stub() {}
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
        float d;
        float da;
        float db;
        d = (long double)skill->GetLevel() * 0.15 + 0.05;
        Victim = skill->GetVictim();
        Victim->SetProbability(d);
        v3 = skill->GetVictim();
        v3->SetRatio(154.0);
        v4 = skill->GetVictim();
        v4->SetShowicon(0);
        da = (long double)skill->GetLevel() * 0.15 + 0.05;
        v5 = skill->GetVictim();
        v5->SetAmount(da);
        db = -0.05 - (long double)skill->GetLevel() * 0.15;
        v6 = skill->GetVictim();
        v6->SetValue(db);
        v7 = skill->GetVictim();
        v7->SetTigerform(1);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 1000, 11800, 87000, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
    int GetCoolingtime(Skill *skill) const
    {
        return 6000;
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
        static const int array[10] = { 9, 29, 59, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 1000, 15000, 120000, 0, 0, 0, 0, 0, 0, 0 };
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
        return (long double)(20 * skill->GetLevel());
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
                               skill->GetLevel (),
                               20 * skill->GetLevel (), 10 * skill->GetLevel (), 5 + 15 * skill->GetLevel (), 5 + 15 * skill->GetLevel ());

        }
#endif
};
}
#endif
