// vr_crush.qc -- ragdolls crushed by doors, lifts, trains and crushers (vr_ragdoll_crush; the engine's
// vr_box3d_crush.cpp finds them; ROUND26.md, "doorcrush"). A ragdoll's part caught between a closing brush and the level
// (or another brush) is cut off at the joint nearest the squeeze, as a cut (limb gore's VR_Limb_Cut; the head's
// VR_Decap_Cut); its trunk (or most of it) crushed gibs the whole body. A living one (knocked down, staggering) dies of
// it: the killing blow cuts that limb (VR_Limb_Arm, VR_Decap_Arm) or gibs it. Living monsters on their feet are no
// ragdolls: doors still stop on them and hurt them (doors.qc door_blocked).

float VR_CRUSH_SPEED = 60;     // units/s: a crushed piece squeezed out along the brush's push (the cut's launch speed)
float VR_CRUSH_GIB_DAMAGE = 500; // a living ragdoll's whole body crushed: past every death's gib health

float vr_crush_calls; // crushes handed on by the engine (the tests)
float vr_crush_cuts;  // limbs cut off by them
float vr_crush_heads; // heads cut off
float vr_crush_gibs;  // bodies gibbed

// The engine's crush (vr_box3d_crush.cpp callCrushes) of ragdoll `m` by brush `mover`: `xJoint` the joint to cut (its
// head's bone: the head), -1 the whole body; `xAt` where, `xDir` the brush's push into it.
void(entity m, entity mover, float xJoint, vector xAt, vector xDir) VR_Crush_Ragdoll =
{
    vr_crush_calls++;
    if(m.vr_gib || !(m.flags & FL_MONSTER) || !isragdoll(m))
    {
        return;
    }
    vector vel = xDir * VR_CRUSH_SPEED;
    float live = m.health > 0;
    if(xJoint < 0)
    {
        if(live)
        {
            dprint(sprintf("crush: %s crushed whole by %s (alive): gibbed\n", m.classname, mover.classname));
            vr_crush_gibs++;
            T_Damage(m, mover, mover, max(0, m.health) + VR_CRUSH_GIB_DAMAGE);
            return;
        }
        if(!cvar_hget(cvarh_vr_corpse_gib) || VR_Corpse_NoGib(1) || !VR_Corpse_Parts(m))
        {
            dprint(sprintf("crush: %s crushed whole by %s, but corpses don't gib here\n", m.classname, mover.classname));
            return;
        }
        dprint(sprintf("crush: %s crushed whole by %s: gibbed\n", m.classname, mover.classname));
        vr_crush_gibs++;
        VR_Corpse_Gib(m, mover, mover, VR_CRUSH_GIB_DAMAGE);
        return;
    }
    if(xJoint == ragdolllimbs(m, 3))
    {
        if(!VR_Decap_Allowed(m))
        {
            return;
        }
        if(live)
        {
            if(VR_Decap_Arm(m, mover, xAt, vel, QVR_DECAP_CRUSH))
            {
                T_Damage(m, mover, mover, m.health + 20);
                vr_crush_heads = vr_crush_heads + (m.vr_headless ? 1 : 0);
            }
            return;
        }
        if(VR_Decap_Cut(m, mover, vel, QVR_DECAP_CRUSH))
        {
            vr_crush_heads++;
        }
        return;
    }
    if(!VR_Limb_Allowed(m))
    {
        return;
    }
    float before = ragdolllimbs(m, 2);
    if(live)
    {
        if(VR_Limb_Arm(m, mover, xAt, vel, QVR_DECAP_CRUSH, xJoint))
        {
            T_Damage(m, mover, mover, m.health + 20);
        }
    }
    else
    {
        VR_Limb_Cut(m, mover, vel, QVR_DECAP_CRUSH, xJoint, FALSE);
    }
    if(ragdolllimbs(m, 2) != before)
    {
        vr_crush_cuts++;
    }
};
