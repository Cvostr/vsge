using System;
using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;

public class CameraComponent : EntityComponent
{
    public CameraComponent(ulong handle) : base(handle)
    {
    }

    public CameraComponent() : base(0)
    {
    }

    public float GetNearPlane()
    {
        return i_GetNearPlane(handle);
    }

    public void SetNearPlane(float near)
    {
        i_SetNearPlane(handle, near);
    }

    public float GetFarPlane()
    {
        return i_GetFarPlane(handle);
    }

    public void SetFarPlane(float near)
    {
        i_SetFarPlane(handle, near);
    }

    public float GetFov()
    {
        return i_GetFov(handle);
    }

    public void SetFov(float fov)
    {
        i_SetFov(handle, fov);
    }

    public float GetAspectRatio()
    {
        return i_GetAspectRatio(handle);
    }

    public void SetAspectRatio(float aspect)
    {
        i_SetAspectRatio(handle, aspect);
    }

    public ulong GetViewMask()
    {
        return i_GetViewMask(handle);
    }

    public void SetViewMask(ulong viewmask)
    {
        i_SetViewMask(handle, viewmask);
    }

    public Mat4 GetProjectionMatrix()
    {
        return i_GetProjectionMatrix(handle);
    }

    public Mat4 GetViewMatrix()
    {
        return i_GetViewMatrix(handle);
    }

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern float i_GetNearPlane(ulong handle);
    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern void i_SetNearPlane(ulong handle, float near);

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern float i_GetFarPlane(ulong handle);
    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern void i_SetFarPlane(ulong handle, float far);
   
    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern float i_GetFov(ulong handle);
    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern void i_SetFov(ulong handle, float fov);

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern float i_GetAspectRatio(ulong handle);
    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern void i_SetAspectRatio(ulong handle, float aspect);

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern ulong i_GetViewMask(ulong handle);
    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern void i_SetViewMask(ulong handle, ulong viewmask);

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern Mat4 i_GetProjectionMatrix(ulong handle);
    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern Mat4 i_GetViewMatrix(ulong handle);
}