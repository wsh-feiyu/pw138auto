#ifndef __CPPGEN_GNET_SKILL255
#define __CPPGEN_GNET_SKILL255
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill255 : public Skill
{
public:
    enum { SKILL_ID = 255 };
    Skill255() : Skill(SKILL_ID) {}
};
#endif
class Skill255Stub : public SkillStub
{
public:
#ifdef _SKILL_SERVER
#endif
    Skill255Stub() : SkillStub(255)
    {
        cls = 6;
        name = L"百步穿杨";
        nativename = "百步穿杨";
        icon = "百步穿杨.dds";
        max_level = 10;
        type = 5;
        apcost = 0;
        arrowcost = 0;
        apgain = 0;
        attr = 1;
        rank = 1;
        eventflag = 2;
        time_type = 0;
        showorder = 1323;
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
        restrict_weapons.push_back(13);
        effect = "";
        pre_skills.push_back(std::pair<ID, int>(0, 1));
#ifdef _SKILL_SERVER
#endif
    }
    virtual ~Skill255Stub() {}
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
        float r;
        r = (long double)skill->GetLevel() + 1.5;
        Player = skill->GetPlayer();
        Player->SetIncrange(r);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 1000, 2400, 4600, 7700, 11800, 17300, 24600, 34200, 47000, 64000 };
        return array[skill->GetLevel() - 1];
    }
    int GetCoolingtime(Skill *skill) const
    {
        return 0;
    }
    int GetExecutetime(Skill *skill) const
    {
        return 0;
    }
    float GetPraydistance(Skill *skill) const
    {
        PlayerWrapper *Player;
        Player = skill->GetPlayer();
        return Player->GetRange();
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 9, 14, 19, 24, 29, 34, 39, 44, 49, 54 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 1000, 2800, 5600, 9500, 15000, 22000, 32000, 45000, 62000, 85000 };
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
        return Player->GetRange() + 5.0;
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
        return 0.0;
    }
    float GetRadius(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_CLIENT
    int GetIntroduction (Skill * skill, wchar_t * buffer, int length, wchar_t * format) const
        {
            return _snwprintf (buffer, length, format, skill->GetLevel (), skill->GetLevel ());

        }
#endif
};
}
#endif
