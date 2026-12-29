#ifndef __CPPGEN_GNET_SKILL1001
#define __CPPGEN_GNET_SKILL1001
namespace GNET
{
#ifdef _SKILL_SERVER
    class Skill1001:public Skill
    {
      public:
        enum
        { SKILL_ID = 1001 };
          Skill1001 ():Skill (SKILL_ID)
        {
        }
    };
#endif
    class Skill1001Stub:public SkillStub
    {
      public:
#ifdef _SKILL_SERVER
        class State1:public SkillStub::State
        {
          public:
            int GetTime (Skill * skill) const
            {
                return 0;
            }
            bool Quit (Skill * skill) const
            {
                return false;
            }
            bool Loop (Skill * skill) const
            {
                return false;
            }
            bool Bypass (Skill * skill) const
            {
                return false;
            }
            void Calculate (Skill * skill) const
            {
                skill->GetPlayer ()->SetPerform (1);
            }
            bool Interrupt (Skill * skill) const
            {
                return false;
            }
            bool Cancel (Skill * skill) const
            {
                return 0;
            }
            bool Skip (Skill * skill) const
            {
                return 0;
            }
        };
#endif
      Skill1001Stub ():SkillStub (1001)
        {
            // 138 构造：0x87BA436；不再沿用同ID的pww精灵技能定义。
            cls = 127;
            // 宽字符串地址尚未解析；显示名暂取已确认的 nativename，不宣称字节级还原。
            name = L"PK赛观众状态";
            nativename = "PK赛观众状态";
            // 138 icon 引用 unk_8A13AAA，待解析常量；移除错误的精灵图标。
            icon = "";
            max_level = 10;
            type = 4;
            apcost = 0;
            arrowcost = 0;
            apgain = 0;
            attr = 0;
            rank = 0;
            eventflag = 0;
            time_type = 0;
            showorder = 0;
            allow_land = 1;
            allow_air = 0;
            allow_water = 0;
            allow_ride = 0;
            auto_attack = 0;
            long_range = 1;
            restrict_corpse = 0;
            allow_forms = 0;
            // 138 effect 同样引用 unk_8A13AAA；不保留pww精灵技能效果文件。
            effect = "";
            range.type = 5;
            doenchant = true;
            dobless = false;
            commoncooldown = 0;
            commoncooldowntime = 0;
#ifdef _SKILL_SERVER
            statestub.push_back (new State1 ());
#endif
        }
        virtual ~ Skill1001Stub ()
        {
        }
        float GetMpcost (Skill * skill) const
        {
            return 0.0f;
        }
        int GetExecutetime (Skill * skill) const
        {
            return 0;
        }
        int GetCoolingtime (Skill * skill) const
        {
            return 0;
        }
        float GetRadius (Skill * skill) const
        {
            return (float) (0);
        }
        float GetAttackdistance (Skill * skill) const
        {
            return (float) (0);
        }
        float GetAngle (Skill * skill) const
        {
            return (float) (1 - 0.0111111 * (0));
        }
        float GetPraydistance (Skill * skill) const
        {
            return (float) (0);
        }
#ifdef _SKILL_SERVER
        int GetEnmity (Skill * skill) const
        {
            return 0;
        }
        bool StateAttack (Skill * skill) const
        {
            // 138 StateAttack：0x87E7C14，调用顺序与反编译一致。
            skill->GetVictim ()->SetProbability (100.0f);
            skill->GetVictim ()->SetTime (-1.0f);
            skill->GetVictim ()->SetValue (1.0f);
            skill->GetVictim ()->SetGminvisible (1);
            return true;
        }
        bool TakeEffect (Skill * skill) const
        {;
            return true;
        }
        float GetEffectdistance (Skill * skill) const
        {
            return 0.0f;
        }
        float GetHitrate (Skill * skill) const
        {
            return (float) (1.0);
        }
#endif
    };
}
#endif
