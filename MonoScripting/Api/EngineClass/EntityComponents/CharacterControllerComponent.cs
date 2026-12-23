using System;
using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;

public class CharacterControllerComponent : IEntityComponent {
    public CharacterControllerComponent(ulong handle) : base(handle)
    {
    }

    public CharacterControllerComponent() : base(0)
    {
    }

    public bool IsOnGround()
    {
        return i_IsOnGround(handle);
    }

    public void Move(Vec3 direction)
    {
        i_Move(handle, direction);
    }
    
    public Vec3 GetCenter()
    {
        return i_GetCenter(handle);
    }

    public void SetCenter(Vec3 center)
    {
        i_SetCenter(handle, center);
    }

    public Vec2 GetSize()
    {
        i_GetSize(handle, out Vec2 size);
        return size;
    }

    public void SetSize(Vec2 size)
    {
        i_SetSize(handle, size);
    }

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern bool i_IsOnGround(ulong handle);
   
    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern void i_Move(ulong handle, Vec3 dir);

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern Vec3 i_GetCenter(ulong handle);

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern void i_SetCenter(ulong handle, Vec3 center);

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern void i_GetSize(ulong handle, out Vec2 size);

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern void i_SetSize(ulong handle, Vec2 size);
}