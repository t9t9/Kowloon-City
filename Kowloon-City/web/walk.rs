#[path="../../Engine/Physics/foot_motion.rs"]
mod foot;
static mut OUTPUT:[f32;3]=[0.;3];
#[no_mangle]
pub extern "C" fn advance(x:f32,y:f32,z:f32,dx:f32,dz:f32,flags:u32,dt:f32)->*const f32{
 let v=foot::walk_step(foot::Velocity{x,y,z},dx,dz,flags,dt);
 unsafe{ OUTPUT=[v.x,v.y,v.z]; }
 (&raw const OUTPUT).cast()
}
