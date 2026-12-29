#ifndef __CPPGEN_GNET_SKILL190
#define __CPPGEN_GNET_SKILL190
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill190 : public Skill
{
public:
    enum { SKILL_ID = 190 };
    Skill190() : Skill(SKILL_ID) {}
};
#endif
class Skill190Stub : public SkillStub
{
public:
#ifdef _SKILL_SERVER
#endif
    Skill190Stub() : SkillStub(190)
    {
        cls = 7;
        name = L"飞行精通";
        nativename = "飞行精通";
        icon = "飞行精通.dds";
        max_level = 10;
        type = 5;
        apcost = 0;
        arrowcost = 0;
        apgain = 0;
        attr = 0;
        rank = 1;
        eventflag = 2;
        time_type = 0;
        showorder = 1430;
        allow_land = 1;
        allow_air = 1;
        allow_water = 0;
        allow_ride = 0;
        auto_attack = 0;
        long_range = 0;
        restrict_corpse = 0;
        allow_forms = 0;
        range.type = 0;
        doenchant = 0;
        dobless = 0;
        commoncooldown = 0;
        commoncooldowntime = 0;
        effect = "";
        pre_skills.push_back(std::pair<ID, int>(0, 1));
#ifdef _SKILL_SERVER
#endif
    }
    virtual ~Skill190Stub() {}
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
        float inc;
        inc = (long double)skill->GetLevel() * 0.5;
        Player = skill->GetPlayer();
        Player->SetIncfeather(inc);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 500, 1200, 2300, 3850, 5900, 8650, 12300, 17100, 23500, 32000 };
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
        return 0.0;
    }
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 9, 14, 19, 24, 29, 34, 39, 44, 49, 54 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 500, 1400, 2800, 4750, 7500, 11000, 16000, 22500, 31000, 42500 };
        return array[skill->GetLevel() - 1];
    }
    float GetAttackdistance(Skill *skill) const
    {
        return 0.0;
    }
#ifdef _SKILL_SERVER
    float GetEffectdistance(Skill *skill) const
    {
        return 0.0;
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
            return _snwprintf (buffer, length, format, skill->GetLevel (), 0.2 * skill->GetLevel ());

        }
#endif
};
}
#endif
