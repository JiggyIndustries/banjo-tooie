#include "db/skeleton.h"

s32 dbskeleton_entrypoint_0(DbSkeleton* skeleton)
{
    return skeleton->count;
}

f32 dbskeleton_entrypoint_1(DbSkeleton* skeleton)
{
    return skeleton->translationScale;
}

s32 dbskeleton_entrypoint_2(DbSkeleton* skeleton, s32 id, f32 dst[3])
{
    DbSkeletonBone* bone;
    DbSkeletonBone* end;

    bone = skeleton->bones;
    end = bone + skeleton->count;
    for (; bone < end; bone++) {
        if (id == bone->id) {
            ml_vec3f_copy(dst, bone->position);
            return TRUE;
        }
    }
    ml_vec3f_clear(dst);
    return FALSE;
}

s32 dbskeleton_entrypoint_3(DbSkeleton* skeleton, s32 id)
{
    DbSkeletonBone* bone;
    DbSkeletonBone* bones;

    bones = skeleton->bones;
    for (bone = bones; bone < bones + skeleton->count; bone++) {
        if (id == bone->id) {
            return TRUE;
        }
    }
    return FALSE;
}

s32 dbskeleton_entrypoint_4(DbSkeleton* skeleton, s32 index)
{
    return skeleton->bones[index].id;
}
