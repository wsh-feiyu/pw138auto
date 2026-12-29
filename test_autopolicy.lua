-- 从工作区根目录用 Lua 5.1 运行。每个场景重新加载，避免单例状态串到下一个用例。
-- 只验证仓库里的策略如何使用 PlayerAPI，不启动游戏，也不模拟网络或真实动作完成时间。
local root = arg[1] or "robot/Bin/configs/autopolicy/"
if not root:match("[/\\]$") then root = root .. "/" end
local count = 0
local npc, drop = -2147483647, -1073741823
local function scenario(name, fn)
    for file in io.lines(root .. "allfiles.txt") do
        file = file:match("%S+")
        if file then dofile(root .. file:lower()) end
    end
    local s = {selected = 0, obj = 0, tid = 0, distance = 5, dead = false, busy = false,
        weapon = 10, calls = {}, cfg = {attack_skill = {id = -1, is_combo = false},
        assist_skill = {id = 0, is_combo = false}, assist_interval = 60000,
        keeping_time = 3600000, petrol_radius = 20, autopick = 1}}
    local function record(key, ...)
        local args = {...}
        for i,v in ipairs(args) do args[i] = tostring(v) end
        s.calls[#s.calls+1] = key .. "(" .. table.concat(args, ",") .. ")"
    end
    local function pos(x) return {x = x, y = 0, z = 0} end
    PlayerAPI = {
        GetConfigData = function() return s.cfg end,
        IsDead = function() return s.dead end,
        HaveAction = function() return s.busy end,
        GetWeaponEndurance = function() return s.weapon end,
        GetHostOrigPos = function() return pos(0) end,
        GetPos = function() return pos(0) end,
        GetObjectPos = function() return pos(s.distance) end,
        GetSelectedTarget = function() return s.selected end,
        SearchTarget = function() return s.obj, s.tid end,
        NpcCanAttack = function(id) return id == npc end,
        MatterCanPickup = function() return true end,
        GetItemIndex = function() return -1 end,
        StopPolicy = function() record("StopPolicy"); AIManager:ChangePolicy("") end,
        CastSkill = function(...) record("CastSkill", ...); return s.castOK end
    }
    for _,key in ipairs({"NormalAttack", "CastComboSkill", "SelectTarget", "AddIdleAction",
                          "Unselect", "Pickup", "SetInvalidObject", "CancelAction"}) do
        PlayerAPI[key] = function(...) record(key, ...) end
    end
    function s.tick(n, ms) for i=1,n do AIManager:OnTick(ms or 100) end end
    function s.expect(expected)
        local actual = table.concat(s.calls, " ")
        assert(actual == expected, name .. " expected [" .. expected .. "] got [" .. actual .. "]")
        s.calls = {}
    end
    AIManager:ChangePolicy("AutoKillMonster")
    fn(s)
    count = count + 1
    print("PASS " .. name)
end

scenario("select_then_wait_for_action", function(s)
    s.obj = npc
    s.tick(2)
    s.expect("SelectTarget(" .. npc .. ") AddIdleAction(200)")
    s.busy = true
    s.tick(2)
    s.expect("")
    s.selected, s.busy = npc, false
    s.tick(1)
    s.expect("NormalAttack()")
end)
scenario("attack_skill", function(s)
    s.selected, s.cfg.attack_skill.id = npc, 101
    s.tick(2)
    s.expect("CastSkill(101)")
end)
scenario("combo_index_zero", function(s)
    s.selected, s.cfg.attack_skill = npc, {id = 0, is_combo = true}
    s.tick(2)
    s.expect("CastComboSkill(0)")
end)
scenario("money_only", function(s)
    s.obj, s.tid, s.cfg.autopick = drop, 3044, 2
    s.tick(2)
    s.expect("Pickup(" .. drop .. ")")
    s.tid = 1
    s.tick(1)
    s.expect("SetInvalidObject(" .. drop .. ")")
end)
scenario("reject_out_of_range_in_combat", function(s)
    s.obj, s.distance = npc, 21
    AIManager:OnEvent(EVENT_BEHURT, npc)
    s.tick(1)
    s.expect("CancelAction() SetInvalidObject(" .. npc .. ")")
end)
scenario("assist_while_busy", function(s)
    s.busy, s.cfg.assist_skill.id, s.cfg.assist_interval = true, 102, 1000
    AIManager:OnEvent(EVENT_CONFIGCHANGED)
    s.tick(10)
    s.expect("CastSkill(102,true)")
end)
scenario("death_stops", function(s)
    s.dead = true
    s.tick(2)
    s.expect("StopPolicy()")
    assert(AIManager:GetCurPolicy() == nil)
end)
scenario("timeout_waits_then_returns", function(s)
    s.cfg.keeping_time, s.busy, s.castOK = 100, true, true
    AIManager:OnEvent(EVENT_CONFIGCHANGED)
    s.tick(1)
    s.expect("")
    s.busy = false
    s.tick(1)
    s.expect("CastSkill(167) AddIdleAction(1000)")
    AIManager:OnEvent(EVENT_RETURNTOWNOK)
    s.tick(1)
    s.expect("StopPolicy()")
end)
scenario("broken_weapon_no_scroll", function(s)
    s.weapon, s.castOK = 0, false
    s.tick(1)
    s.expect("CastSkill(167) StopPolicy()")
end)
-- 下面记录原策略的边界行为，供移植时决定哪些需要改动。
scenario("selected_target_skips_radius_recheck", function(s)
    s.selected, s.distance = npc, 50
    s.tick(2)
    s.expect("NormalAttack()")
end)
scenario("patrol_restart_retains_timer", function(s)
    s.busy = true
    s.tick(9)
    AIManager:ChangePolicy("")
    AIManager:ChangePolicy("AutoKillMonster")
    s.obj = npc
    s.tick(1)
    s.expect("CancelAction()")
end)
scenario("invalid_selection_unselects", function(s)
    s.selected = 42
    s.tick(2)
    s.expect("Unselect()")
end)
print(count .. " scenarios passed")
