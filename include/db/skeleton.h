#ifndef __DB_SKELETON_H__
#define __DB_SKELETON_H__

#include "common.h"
#include "core2/1EC8070.h"

typedef struct {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ s16 id;
    /* 0x0E */ s16 parent; // bone index, -1 for the root
} DbSkeletonBone;

typedef struct DbSkeleton {
    /* 0x00 */ f32 translationScale; // what animation translations are multiplied by
    /* 0x04 */ s16 count;
    /* 0x08 */ DbSkeletonBone bones[1];
} DbSkeleton;

s32 _dbskeleton_entrypoint_0(DbSkeleton *);
f32 _dbskeleton_entrypoint_1(DbSkeleton *);
s32 _dbskeleton_entrypoint_2(DbSkeleton *, s32, f32[3]);
s32 _dbskeleton_entrypoint_3(DbSkeleton *, s32);
s32 _dbskeleton_entrypoint_4(DbSkeleton *, s32);

#endif // __DB_SKELETON_H__
