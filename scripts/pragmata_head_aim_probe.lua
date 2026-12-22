-- Pragmata VR: Head aim. While you hold aim, the player's shots go where the head looks.
--
-- Based on "PragmataVR Head Aim v1.0" by Dan-Danan:
--   https://github.com/scubasteve2365/Pragmata-VR/issues/1
-- The aiming method and its safety checks are Dan-Danan's. Adapted for Pragmata VR by scubasteve2365:
--   * it follows the Head aim row in the mod menu (off by default) through vrmod:is_head_aim_enabled();
--   * no hook is installed until Head aim is first turned on, and the hooks do nothing while it is off;
--   * it writes no file, messages go to re2_framework_log.txt;
--   * after an error it stops itself, and turning Head aim off and on tries again;
--   * it also covers the weapons that shoot from the muzzle at the camera's target, not only those that shoot from the
--     camera. Weapons that shoot along the barrel are left alone;
--   * it tells the mod whether the held weapon's shots follow the head, so the reticle is where the shots go.
-- The file keeps the original's name, so it replaces a copy a player installed (two copies would both hook the shot).

if not sdk or not re or not log or not thread or not thread.get_hook_storage then return end

local function say(text) log.info('[PragmataVR] Head aim script: ' .. text) end

if not vrmod or type(vrmod.is_head_aim_enabled) ~= 'function' or type(vrmod.set_head_aim_state) ~= 'function' then
    say('off, this dinput8.dll has no Head aim setting, or an older one')
    return
end

local MAX_ANGLE_DEG = 75     -- a bigger turn than this is not applied
local LOG_EVERY_S = 10       -- counter line while Head aim is on and shots came in

local on = false             -- the menu setting, read once per frame
local disabled = false       -- stopped after an error, until Head aim is turned off and on
local active = nil           -- the shot that has the camera turned right now; there is never more than one
local frame, aim, aim_frame = 0, false, -100
local hooked = {}
local last = nil             -- the last applied shot, for the counter line
local logged_calls, next_log = 0, 0

-- The game's shot functions that aim with the camera, and the app.WeaponShotPosType that leads to each.
local CALC = 'app.Weapon.ShotParameterCalculator'
local PATHS = {
    {name = 'camera', type_field = 'CameraHash', method = 'getShotPosAndRotationFromCameraToCameraAxisZ'},
    {name = 'muzzle to target', type_field = 'DefaultHash', method = 'getShotPosAndRotationFromMuzzleToCameraTarget'},
}
for _, p in ipairs(PATHS) do p.calls, p.applied, p.restored, p.skipped = 0, 0, 0, {} end

-- What the mod is told once per frame while Head aim is on (vrmod:set_head_aim_state).
local CAMERA, HEAD, STOPPED, READY = 0, 1, 2, 3 -- READY: a covered weapon, but not aiming
local covered = nil          -- shot type hash -> path, read from the game when Head aim is turned on
local held, held_frame = CAMERA, -100
local held_text, held_logs = nil, 0

local function stop(reason)
    if not disabled then
        disabled = true
        say('stopped after an error, turn Head aim off and on to try again: ' .. tostring(reason))
    end
end

local function skip(path, reason) path.skipped[reason] = (path.skipped[reason] or 0) + 1 end

local function comps(v, n)
    local t = {}
    for i, k in ipairs(n == 4 and {'x', 'y', 'z', 'w'} or {'x', 'y', 'z'}) do
        local a = v[k]
        assert(type(a) == 'number' and a == a and math.abs(a) < math.huge, 'invalid ' .. k)
        t[i] = a
    end
    return t
end

local function near(a, b, tol)
    for i = 1, #a do if math.abs(a[i] - b[i]) > tol then return false end end
    return true
end

local function qangle(a, b)
    local dot, aa, bb = 0, 0, 0
    for i = 1, 4 do dot = dot + a[i] * b[i]; aa = aa + a[i] ^ 2; bb = bb + b[i] ^ 2 end
    assert(aa > 0.9 and aa < 1.1 and bb > 0.9 and bb < 1.1, 'invalid quaternion norm')
    return math.deg(2 * math.acos(math.min(1, math.abs(dot) / math.sqrt(aa * bb))))
end

local function axes(q)
    local x, y, z, w = table.unpack(q)
    return {{1 - 2 * (y * y + z * z), 2 * (x * y + w * z), 2 * (x * z - w * y)},
            {2 * (x * y - w * z), 1 - 2 * (x * x + z * z), 2 * (y * z + w * x)},
            {2 * (x * z + w * y), 2 * (y * z - w * x), 1 - 2 * (x * x + y * y)}}
end

local function same(a, b)
    return a ~= nil and b ~= nil and a:get_address() == b:get_address()
end

local function get_player()
    local cm = assert(sdk.get_managed_singleton('app.CharacterManager'), 'no CharacterManager')
    return cm:call('getPlayerHandle')
end

-- The weapon in hand and the event weapon, either can be missing.
local function player_weapons(player)
    return player:call('getWeapon', player:call('get_CurrentReadyWeaponHash')), player:call('getEventWeapon')
end

local function is_player_weapon(weapon)
    local ready, event = player_weapons(assert(get_player(), 'no player handle'))
    return same(weapon, ready) or same(weapon, event)
end

-- The weapon's shot type hash, or nil when it cannot be read.
local function shot_type(weapon)
    local ok, h = pcall(function()
        return weapon:get_field('_WeaponParameter'):get_field('_ShotPosTypeSelector'):get_field('_TypeSelectHash')
    end)
    return ok and type(h) == 'number' and h or nil
end

local function read_covered_types()
    local t = assert(sdk.find_type_definition('app.WeaponShotPosType'), 'app.WeaponShotPosType not found')
    local c = {}
    for _, p in ipairs(PATHS) do
        local h = assert(t:get_field(p.type_field), p.type_field .. ' not found'):get_data(nil)
        assert(type(h) == 'number', p.type_field .. ' not readable')
        c[h] = p
    end
    return c
end

-- HEAD only when every weapon the player has out is known and covered.
local function read_held()
    local state, text = CAMERA, 'none'
    local ok, err = pcall(function()
        local player = get_player()
        if not player then return end
        local ready, event = player_weapons(player)
        local names, all = {}, true
        for _, w in ipairs({ready or false, event or false}) do
            if w then
                local h = shot_type(w)
                local p = h and covered[h]
                names[#names + 1] = string.format('%s (%s)', w:get_type_definition():get_full_name(),
                    p and p.name or 'shot type ' .. tostring(h) .. ', not covered')
                all = all and p ~= nil
            end
        end
        if #names > 0 then state, text = all and HEAD or CAMERA, table.concat(names, ' and ') end
    end)
    if not ok then state, text = CAMERA, 'not readable, ' .. tostring(err) end
    held, held_frame = state, frame
    if text ~= held_text then
        held_text = text
        if held_logs < 60 then
            held_logs = held_logs + 1
            say('held weapon: ' .. text .. (state == HEAD and '; aimed shots follow the head' or '; shots follow the camera'))
        end
    end
end

local FIELDS = {'_Rotation', '_AxisX', '_AxisY', '_AxisZ'}
local GETTERS = {'get_Rotation', 'get_AxisX', 'get_AxisY', 'get_AxisZ'}

-- Puts the camera status back and reads it back.
local function restore(tx)
    local errors = {}
    for i = tx.touched, 1, -1 do
        local ok, err = pcall(function()
            tx.status:set_field(FIELDS[i], tx.old[i])
            local actual = comps(tx.status:call(GETTERS[i]), i == 1 and 4 or 3)
            assert(near(actual, tx.baseline[i], 0.001), 'restore mismatch ' .. FIELDS[i])
        end)
        if not ok then errors[#errors + 1] = tostring(err) end
    end
    if #errors > 0 then
        stop('restore failed: ' .. table.concat(errors, '; '))
    else
        tx.path.restored = tx.path.restored + 1
    end
end

local function on_camera_update(args)
    if not on then return end
    local ok, a = pcall(function()
        local obj = assert(sdk.to_managed_object(args[2]))
        return assert(obj:call('get_CurrentCameraParam')):call('get_Aim')
    end)
    aim = ok and a == true
    aim_frame = frame
    if not disabled then read_held() end
end

local function before_shot(path, args)
    if not on or disabled then return end
    path.calls = path.calls + 1
    -- One shot function can call the other. The outer one has turned the camera already and puts it back.
    if active then skip(path, 'inside another shot call'); return end
    local tx = nil
    local ok, err = pcall(function()
        if not aim or frame - aim_frame > 2 then skip(path, 'not aiming'); return end
        if not vrmod:is_hmd_active() then skip(path, 'no headset'); return end
        local weapon = assert(sdk.to_managed_object(args[2]), 'no weapon argument')
        if not is_player_weapon(weapon) then skip(path, 'not the player\'s weapon'); return end
        if not covered[shot_type(weapon) or false] then skip(path, 'shot type not covered'); return end
        local cs = assert(sdk.get_managed_singleton('app.CameraSystem'), 'no CameraSystem')
        local st = assert(cs:call('getCameraStatus', 0), 'no camera status')
        local target = vrmod:get_last_render_matrix():to_quat() -- the head's orientation in the game world
        local tq = comps(target, 4)
        local bq = comps(st:call('get_Rotation'), 4)
        local angle = qangle(bq, tq)
        if angle > MAX_ANGLE_DEG then skip(path, 'head turned too far'); return end
        tx = {path = path, frame = frame, status = st, old = {}, baseline = {}, touched = 0}
        for i = 1, 4 do
            local n = i == 1 and 4 or 3
            tx.old[i] = assert(st:get_field(FIELDS[i]), 'no field ' .. FIELDS[i])
            tx.baseline[i] = comps(st:call(GETTERS[i]), n)
            assert(near(comps(tx.old[i], n), tx.baseline[i], 0.001), 'field mismatch ' .. FIELDS[i])
        end
        local orig = axes(bq)
        for i = 1, 3 do assert(near(orig[i], tx.baseline[i + 1], 0.01), 'axis convention mismatch') end
        local a = axes(tq)
        local values = {target, Vector3f.new(table.unpack(a[1])), Vector3f.new(table.unpack(a[2])), Vector3f.new(table.unpack(a[3]))}
        local expected = {tq, a[1], a[2], a[3]}
        for i = 1, 4 do
            tx.touched = i
            st:set_field(FIELDS[i], values[i])
            assert(near(comps(st:call(GETTERS[i]), i == 1 and 4 or 3), expected[i], 0.001), 'write mismatch ' .. FIELDS[i])
        end
        thread.get_hook_storage().head_aim_tx = tx -- this call's own storage, so only its own after_shot sees it
        path.applied = path.applied + 1
        last = {path = path.name, angle = angle, camera = tx.baseline[4], head = a[3]}
        active = tx
    end)
    if not ok then
        if tx and tx.touched > 0 then restore(tx) end
        stop(err)
    end
end

-- Runs its restore even when Head aim was turned off between the two halves of a shot.
local function after_shot(retval)
    if not active then return retval end
    local storage = thread.get_hook_storage()
    if storage and storage.head_aim_tx == active then
        local tx = active
        storage.head_aim_tx = nil
        active = nil
        restore(tx)
    end
    return retval
end

local function hook(type_name, method_name, pre, post)
    if hooked[method_name] then return true end
    local ok, err = pcall(function()
        local t = assert(sdk.find_type_definition(type_name), type_name .. ' not found')
        sdk.hook(assert(t:get_method(method_name), method_name .. ' not found'), pre, post)
    end)
    if not ok then stop(err); return false end
    hooked[method_name] = true
    say('hook in place: ' .. type_name .. '.' .. method_name)
    return true
end

local function turned_on()
    disabled = false
    aim, aim_frame = false, -100
    held, held_frame, held_text = CAMERA, -100, nil
    say('on')
    local ok, types = pcall(read_covered_types)
    if not ok then stop(types); return end
    covered = types
    for _, p in ipairs(PATHS) do
        if not hook(CALC, p.method, function(args) return before_shot(p, args) end, after_shot) then return end
    end
    hook('app.PlayerCameraController', 'onCameraUpdate', on_camera_update, function(retval) return retval end)
end

local function total_calls()
    local n = 0
    for _, p in ipairs(PATHS) do n = n + p.calls end
    return n
end

local function counter_line(when)
    local s = when .. ':'
    for _, p in ipairs(PATHS) do
        local parts = {}
        for reason, n in pairs(p.skipped) do parts[#parts + 1] = reason .. ' ' .. n end
        table.sort(parts)
        s = s .. string.format(' [%s] shot calls %d, applied %d, restored %d, skipped: %s;', p.name, p.calls, p.applied, p.restored,
            #parts > 0 and table.concat(parts, ', ') or 'none')
    end
    if last then
        s = s .. string.format(' last shot [%s] turned %.1f deg, camera axis Z (%.3f, %.3f, %.3f), head axis Z (%.3f, %.3f, %.3f)',
            last.path, last.angle, last.camera[1], last.camera[2], last.camera[3], last.head[1], last.head[2], last.head[3])
    end
    say(s)
    logged_calls = total_calls()
end

re.on_frame(function()
    frame = frame + 1
    local now_on = vrmod:is_head_aim_enabled() == true
    if now_on ~= on then
        on = now_on
        if on then turned_on() else counter_line('off') end
    end
    -- A shot is over within one frame. If its second half never came, the game has set the camera again by now: let go of it.
    if active and frame - active.frame > 5 then
        active = nil
        stop('a shot call never finished')
    end
    if not on then return end
    local state = frame - held_frame <= 10 and held or CAMERA
    if state == HEAD and not aim then state = READY end
    vrmod:set_head_aim_state(disabled and STOPPED or state)
    if total_calls() ~= logged_calls and os.time() >= next_log then
        next_log = os.time() + LOG_EVERY_S
        counter_line('on')
    end
end)

say('ready, off until Head aim is turned on in the mod menu (no hooks installed)')
