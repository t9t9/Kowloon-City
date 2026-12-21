//! Fixed-step pedestrian controller. The caller sweeps the resulting velocity
//! against the current scene and feeds the resolved velocity back next tick.
#[repr(C)]
#[derive(Default, Copy, Clone, Debug)]
pub struct Velocity { pub x: f32, pub y: f32, pub z: f32 }

#[no_mangle]
pub extern "C" fn walk_step(v: Velocity, dx: f32, dz: f32, flags: u32, dt: f32) -> Velocity {
    let dt = dt.clamp(0.0, 0.05);
    let floor = flags & 1 != 0;
    let jumping = floor && flags & 2 != 0;
    let speed = if flags & 8 != 0 { 1.32 } else if flags & 4 != 0 { 5.25 } else { 2.65 };
    let len = dx.hypot(dz);
    let k = speed / len.max(1.0);
    let (ax,az) = (dx*k-v.x, dz*k-v.z);
    let accel = if !floor { 6.0 } else if len < 0.001 { 32.0 } else { 23.0 };
    let factor = (accel*dt / ax.hypot(az).max(0.00001)).min(1.0);
    Velocity {
        x: v.x + ax*factor,
        y: if jumping { 4.45 } else if floor { -0.1 } else { (v.y-14.0*dt).max(-33.0) },
        z: v.z + az*factor
    }
}

#[cfg(test)]
mod test {
    use super::*;
    #[test] fn normalize_and_stop() {
        let mut v=Velocity::default();
        for _ in 0..120 { v=walk_step(v,1.,1.,5,1./120.); }
        assert!((v.x.hypot(v.z)-5.25).abs()<1e-4);
        for _ in 0..30 { v=walk_step(v,0.,0.,1,1./120.); }
        assert!(v.x.abs()+v.z.abs() < 0.0001);
    }
    #[test] fn jump_only_on_floor() {
        let v=walk_step(Velocity::default(),0.,0.,3,0.01);
        let v2=walk_step(v,0.,0.,2,0.01);
        assert!(v.y>4. && v2.y<v.y);
    }
    #[test] fn stable_at_different_rates() {
        for fps in [30,60,120,240] {
            let mut v=Velocity::default();
            for _ in 0..fps { v=walk_step(v,0.,-1.,9,1./fps as f32); }
            assert!((v.z+1.32).abs()<1e-4);
        }
    }
}
