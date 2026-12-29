-- 单目标验证只开放所需能力，未适配路径被调用时会报错停机。
local snapshot, intent
PlayerAPI = {}
function PlayerAPI.GetConfigData()
    return {attack_skill={id=snapshot.skill,is_combo=false}, assist_skill={id=0,is_combo=false},
        assist_interval=60000, keeping_time=snapshot.limit, petrol_radius=snapshot.radius, autopick=0}
end
function PlayerAPI.GetPos() return {x=0,y=0,z=0} end
PlayerAPI.GetHostOrigPos = PlayerAPI.GetPos
function PlayerAPI.GetObjectPos(id)
    assert(id == snapshot.target)
    return {x=snapshot.distance,y=0,z=0}
end
-- C++ 在进入脚本前检查死亡和耐久，任一条件不满足时已直接停机。
function PlayerAPI.IsDead() return false end
function PlayerAPI.GetWeaponEndurance() return 1 end
function PlayerAPI.HaveAction() return snapshot.busy end
function PlayerAPI.GetSelectedTarget() return snapshot.selected end
function PlayerAPI.SearchTarget() return snapshot.target, 0 end
function PlayerAPI.NpcCanAttack(id) return id == snapshot.target and snapshot.distance <= snapshot.radius end
function PlayerAPI.SelectTarget(id)
    assert(id == snapshot.target and snapshot.selected == 0 and intent == nil)
    intent = 'select'
end
function PlayerAPI.AddIdleAction(ms)
    -- 200 ms 只是最短等待，是否选中由宿主的确认事件决定。
    assert(intent == 'select' and ms == 200)
end
function PlayerAPI.NormalAttack()
    assert(snapshot.selected == snapshot.target and intent == nil)
    intent = 'attack'
    return true
end
-- 技能攻击：同样上报 'attack'，由桥接层按 ini 的 skill 决定普攻还是施法。
function PlayerAPI.CastSkill(id)
    assert(snapshot.selected == snapshot.target and intent == nil and id == snapshot.skill)
    intent = 'attack'
    return true
end
function PlayerAPI.StopPolicy() intent = 'stop' end
function updatePolicy(first, elapsed, target, selected, distance, radius, limit, busy, skill)
    snapshot = {target=target, selected=selected, distance=distance, radius=radius, limit=limit, busy=busy, skill=skill}
    intent = nil
    if first then
        assert(AIManager:ChangePolicy('AutoKillMonster'))
        assert(AIManager:GetCurPolicy() == AutoKillMonster)
    end
    AIManager:OnTick(elapsed)
    return intent or 'idle'
end
