using System;
using System.Runtime.CompilerServices;

public abstract class EntityScript
{
    private ulong entity_ptr = 0;
    private ulong script_ptr = 0;

    public Entity GetEntity()
    {
        return new Entity(entity_ptr);
    }

    public bool IsActive()
    {
        return i_IsActive(script_ptr);
    }

    public void SetActive(bool active)
    {
        i_SetActive(script_ptr, active);
    }

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern bool i_IsActive(ulong handle);

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern void i_SetActive(ulong handle, bool active);
}