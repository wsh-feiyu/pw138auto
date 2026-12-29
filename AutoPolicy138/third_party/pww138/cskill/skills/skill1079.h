#ifndef __CPPGEN_GNET_SKILL1079
#define __CPPGEN_GNET_SKILL1079
namespace GNET
{
#ifdef _SKILL_SERVER
    class Skill1079:public Skill
    {
      public:
        enum
        { SKILL_ID = 1079 };
          Skill1079 ():Skill (SKILL_ID)
        {
        }
    };
#endif
    class Skill1079Stub:public SkillStub
    {
      public:
#ifdef _SKILL_SERVER
        class State1:public SkillStub::State
        {
          public:
            int GetTime (Skill * skill) const
            {
                return 500;
            }
            bool Quit (Skill * skill) const
            {
                return 0;
            }
            bool Loop (Skill * skill) const
            {
                return 0;
            }
            bool Bypass (Skill * skill) const
            {
                return 0;
            }
            void Calculate (Skill * skill) const
            {
                skill->GetPlayer ()->SetPray (1);
            }
            bool Interrupt (Skill * skill) const
            {
                return 0;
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
#ifdef _SKILL_SERVER
        class State2:public SkillStub::State
        {
          public:
            int GetTime (Skill * skill) const
            {
                return 500;
            }
            bool Quit (Skill * skill) const
            {
                return 0;
            }
            bool Loop (Skill * skill) const
            {
                return 0;
            }
            bool Bypass (Skill * skill) const
            {
                return 0;
            }
            void Calculate (Skill * skill) const
            {
                // 138 State2::Calculate，地址 0x881527A。
                skill->SetRatio (static_cast<float>(static_cast<long double>(skill->GetLevel ()) * 0.5 - 1.0));
                skill->SetDamage (skill->GetAttack ());
                skill->SetGolddamage (skill->GetMagicdamage ());
                skill->GetPlayer ()->SetPerform (1);
            }
            bool Interrupt (Skill * skill) const
            {
                return 0;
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
#ifdef _SKILL_SERVER
        class State3:public SkillStub::State
        {
          public:
            int GetTime (Skill * skill) const
            {
                return 0;
            }
            bool Quit (Skill * skill) const
            {
                return 0;
            }
            bool Loop (Skill * skill) const
            {
                return 0;
            }
            bool Bypass (Skill * skill) const
            {
                return 0;
            }
            void Calculate (Skill * skill) const
            {
            }
            bool Interrupt (Skill * skill) const
            {
                return 0;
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
      Skill1079Stub ():SkillStub (1079)
        {
            cls = 127;
            nativename = "九渊-罗克技能2";
            max_level = 10;
            type = 1;
            apcost = 0;
            arrowcost = 0;
            apgain = 0;
            attr = 2;
            rank = 0;
            eventflag = 0;
            time_type = 0;
            showorder = 0;
            allow_land = 1;
            allow_air = 1;
            allow_water = 1;
            allow_ride = 0;
            auto_attack = 0;
            long_range = 0;
            restrict_corpse = 0;
            allow_forms = 1;
            effect = "怪物光翼技能攻击.sgc";
            doenchant = 0;
            dobless = 0;
            commoncooldown = 0;
            commoncooldowntime = 0;
            range.type = 4; // 138 构造函数，地址 0x87C2ABE。
#ifdef _SKILL_SERVER
            statestub.push_back (new State1 ());
            statestub.push_back (new State2 ());
            statestub.push_back (new State3 ());
#endif
        }
        virtual ~ Skill1079Stub ()
        {
        }
        float GetMpcost (Skill * skill) const
        {
            return 0.0;
        }
        int GetExecutetime (Skill * skill) const
        {
            return 500;
        }
        int GetCoolingtime (Skill * skill) const
        {
            return 0;
        }
        float GetHitrate (Skill * skill) const
        {
            return 1.0;
        }
        float GetAttackdistance (Skill * skill) const
        {
            return 0.0;
        }
        float GetEffectdistance (Skill * skill) const
        {
            return 0.0;
        }
        float GetPraydistance (Skill * skill) const
        {
            return 45.0;
        }
        float GetAngle (Skill * skill) const
        {
            return 0.000001;
        }
        float GetCpcost (Skill * skill) const
        {
            return 0.0;
        }
        int GetEnmity (Skill * skill) const
        {
            return 0;
        }
        float GetGpcost (Skill * skill) const
        {
            return 0.0;
        }
        float GetRadius (Skill * skill) const
        {
            return 20.0;
        }
#ifdef _SKILL_SERVER
        bool TakeEffect (Skill * skill) const
        {
            return true;
        }
#endif
    };
}
#endif
