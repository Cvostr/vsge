using System;
using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;

public class EntityComponent : InternalObject {

    public EntityComponent(ulong handle) : base(handle)
    {
    }

    public EntityComponent()
    {
    }

    public Entity GetEntity() {
        return new Entity(i_GetEntity(handle));
    }

    public bool IsActive() {
        return i_IsActive(handle);
    }

    public void SetActive(bool active) {
        i_SetActive(handle, active);
    }

    int GetComponentType() {
        return i_GetType(handle);
    }

    public static int GetComponentID<T>()
    {
        if (typeof(T).Equals(typeof(LightSourceComponent)))
            return 1;
        if (typeof(T).Equals(typeof(MaterialComponent)))
            return 2;
        if (typeof(T).Equals(typeof(MeshComponent)))
            return 3;
        if (typeof(T).Equals(typeof(AnimatorComponent)))
            return 4;
        if (typeof(T).Equals(typeof(ParticleEmitterComponent)))
            return 5;
        if (typeof(T).Equals(typeof(AudioSourceComponent)))
            return 6;
        if (typeof(T).Equals(typeof(CameraComponent)))
            return 7;
        if (typeof(T).Equals(typeof(RigidBodyComponent)))
            return 8;
        if (typeof(T).Equals(typeof(ColliderComponent)))
            return 9;
        if (typeof(T).Equals(typeof(TerrainComponent)))
            return 11;
        if (typeof(T).Equals(typeof(CharacterControllerComponent)))
            return 13;
        if (typeof(T).Equals(typeof(EnvironmentProbeComponent)))
            return 14;

        return -1;
    }

    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern ulong i_GetEntity(ulong handle);
    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern bool i_IsActive(ulong handle);
    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern void i_SetActive(ulong handle, bool active);
    [MethodImpl(MethodImplOptions.InternalCall)]
    private static extern int i_GetType(ulong handle);

}