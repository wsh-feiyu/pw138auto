#ifndef __CPPGEN_GNET_SKILL510
#define __CPPGEN_GNET_SKILL510
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill510 : public Skill
{
public:
    enum { SKILL_ID = 510 };
    Skill510() : Skill(SKILL_ID) {}
};
#endif
class Skill510Stub : public SkillStub
{
public:
#ifdef _SKILL_SERVER
#endif
    Skill510Stub() : SkillStub(510)
    {
        cls = 4;
        name = L"真·野性回复";
        nativename = "真·野性回复";
        icon = "野性回复1.dds";
        max_level = 1;
        type = 5;
        apcost = 0;
        arrowcost = 0;
        cpgain = 0;
        apgain = 0;
        attr = 1;
        rank = 20;
        eventflag = 1;
        is_senior = 1;
        time_type = 0;
        showorder = 1510;
        allow_land = 1;
        allow_air = 1;
        allow_water = 1;
        allow_ride = 0;
        auto_attack = 0;
        long_range = 0;
        restrict_corpse = 0;
        allow_forms = 1;
        range.type = 0;
        doenchant = 0;
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        restrict_weapons.push_back(9);
        effect = "";
        pre_skills.push_back(std::pair<ID, int>(109, 10));
#ifdef _SKILL_SERVER
#endif
    }
    virtual ~Skill510Stub() {}
#ifdef _SKILL_SERVER
    float GetHitrate(Skill *skill) const
    {
        return 1.0;
    }
#endif
#ifdef _SKILL_SERVER
    bool TakeEffect(Skill *skill) const
    {
        PlayerWrapper *Player;
        PlayerWrapper *v3;
        Player = skill->GetPlayer();
        Player->SetInchpgen(50.0);
        v3 = skill->GetPlayer();
        v3->SetIncmpgen(20.0);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 1000000, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
#ifdef _SKILL_SERVER
    int GetAttackspeed(Skill *skill) const
    {
        return 0;
    }
#endif
    int GetCoolingtime(Skill *skill) const
    {
        return 4000;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 1500;
    }
    float GetPraydistance(Skill *skill) const
    {
        PlayerWrapper *Player;
        double v4;
        Player = skill->GetPlayer();
        v4 = Player->GetRange() + 3.0;
        return (long double)skill->GetLevel() * 0.2 + v4;
    }
    int GetRequiredItem(Skill *skill) const
    {
        static const int array[10] = { 9581, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 89, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 1000000, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        return array[skill->GetLevel() - 1];
    }
    float GetAttackdistance(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_SERVER
    float GetEffectdistance(Skill *skill) const
    {
        return 25.0;
    }
#endif
    float GetAngle(Skill *skill) const
    {
        return 1.0 - ((long double)skill->GetLevel() * 2.5 + 20.0) * 0.0111111;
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
        return (long double)(skill->GetLevel() + 18);
    }
    float GetRadius(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_CLIENT
        int GetIntroduction (Skill * skill, wchar_t * buffer, int length, wchar_t * format) const
        {
            return _snwprintf (buffer, length, format, 25);

        }
#endif
};
}
#endif
