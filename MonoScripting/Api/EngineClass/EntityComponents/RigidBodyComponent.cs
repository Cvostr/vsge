using System;
using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;

public class RigidBodyComponent : EntityComponent
{
    public RigidBodyComponent(ulong handle) : base(handle)
    {
    }

    public RigidBodyComponent() : base(0)
    {
    }

    public float GetMass()
    {
        return i_GetMass(handle);
    }

    public void SetMass(float mass)
    {
        i_SetMass(handle, mass);
    }

    public float GetFriction()
    {
        return i_GetFriction(handle);
    }

    public void SetFriction(float friction)
    {
        i_SetFriction(handle, friction);
    }

    public void ApplyCentralImpulse(Vec3 impulse)
    {
        i_ApplyCentralImpulse(handle, impulse);
    }

    public void ApplyCentralForce(Vec3 force)
    {
        i_ApplyCentralForce(handle, force);
    }

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern float i_GetMass(ulong handle);
    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern void i_SetMass(ulong handle, float mass);

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern float i_GetFriction(ulong handle);
    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern void i_SetFriction(ulong handle, float friction);

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern void i_ApplyCentralImpulse(ulong handle, Vec3 impulse);
    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern void i_ApplyCentralForce(ulong handle, Vec3 force);
}