#ifndef __CPPGEN_GNET_SKILL109
#define __CPPGEN_GNET_SKILL109
namespace GNET
{
#ifdef _SKILL_SERVER
class Skill109 : public Skill
{
public:
    enum { SKILL_ID = 109 };
    Skill109() : Skill(SKILL_ID) {}
};
#endif
class Skill109Stub : public SkillStub
{
public:
#ifdef _SKILL_SERVER
#endif
    Skill109Stub() : SkillStub(109)
    {
        cls = 4;
        name = L"野性回复";
        nativename = "野性回复";
        icon = "野性回复.dds";
        max_level = 10;
        type = 5;
        apcost = 0;
        arrowcost = 0;
        cpgain = 0;
        apgain = 0;
        attr = 1;
        rank = 0;
        eventflag = 1;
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
        pre_skills.push_back(std::pair<ID, int>(0, 1));
#ifdef _SKILL_SERVER
#endif
    }
    virtual ~Skill109Stub() {}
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
        float v4;
        v4 = (float)(4 * skill->GetLevel());
        Player = skill->GetPlayer();
        Player->SetInchpgen(v4);
        return 1;
    }
#endif
    int GetRequiredSp(Skill *skill) const
    {
        static const int array[10] = { 320, 1200, 2560, 4640, 7360, 11120, 16000, 22480, 31120, 42560 };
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
    int GetRequiredLevel(Skill *skill) const
    {
        static const int array[10] = { 6, 11, 16, 21, 26, 31, 36, 41, 46, 51 };
        return array[skill->GetLevel() - 1];
    }
    int GetRequiredMoney(Skill *skill) const
    {
        static const int array[10] = { 352, 1280, 3040, 5600, 9600, 14400, 20800, 29600, 40800, 56000 };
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
            return _snwprintf (buffer, length, format, skill->GetLevel (), 2 * skill->GetLevel ());

        }
#endif
};
}
#endif
