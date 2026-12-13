// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkWorldOperationQueue.obj).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_WORLD_UTIL_HKWORLDOPERATIONQUEUE_H
#define HK_SDK_PHYSICS_HKDYNAMICS_WORLD_UTIL_HKWORLDOPERATIONQUEUE_H
#include <hkbase/hkBase.h>
#include <hkbase/htl/hkArray.h>
#include <hkbase/multithreaded/hkCriticalSection.h>
#include <hkmath/hkMath.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkdynamics/motion/hkMotion.h>
class hkConstraintInstance;
class hkWorldObject;
class hkEntity;
class hkRigidBody;
class hkAction;
class hkPhantom;
class hkShape;

namespace hkWorldOperation
{
    // Type location src: inferred.
    class UserCallback : public hkReferencedObject
    {
    public:
        HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_DYNAMICS);

        virtual void worldOperationUserCallback(void* userData) = 0;
    };
    // Type location src: inferred.
    enum Type
    {
        OPERATION_ID_ANY = 0, ENTITY_ADD, ENTITY_REMOVE, ENTITY_UPDATE_BROAD_PHASE, RIGIDBODY_SET_MOTION_TYPE,
        WORLD_OBJECT_SET_SHAPE, ENTITY_BATCH_ADD, ENTITY_BATCH_REMOVE, CONSTRAINT_ADD, CONSTRAINT_REMOVE,
        ACTION_ADD, ACTION_REMOVE, ISLAND_MERGE, PHANTOM_ADD, PHANTOM_REMOVE,
        PHANTOM_BATCH_ADD, PHANTOM_BATCH_REMOVE, PHANTOM_UPDATE_BROAD_PHASE, UPDATE_FILTER_ENTITY, UPDATE_FILTER_PHANTOM,
        UPDATE_FILTER_WORLD, UPDATE_MOVED_BODY_INFO, ENTITY_BATCH_REINTEGRATE_AND_RECOLLIDE, RIGIDBODY_SET_POSITION_AND_ROTATION, RIGIDBODY_SET_LINEAR_VELOCITY,
        RIGIDBODY_SET_ANGULAR_VELOCITY, RIGIDBODY_APPLY_LINEAR_IMPULSE, RIGIDBODY_APPLY_POINT_IMPULSE, RIGIDBODY_APPLY_ANGULAR_IMPULSE, WORLD_OBJECT_ADD_REFERENCE,
        WORLD_OBJECT_REMOVE_REFERENCE, ACTIVATE_REGION, ACTIVATE_ENTITY, DEACTIVATE_ENTITY, USER_CALLBACK
    };
    // Type location src: inferred.
    struct BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE BaseOperation(Type type) : m_type(type) {}
        hkEnum<Type, hkUint8> m_type;  // +0x0. Name src: FNV PDB
    };
    // Type location src: inferred.
    struct AddEntity : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE AddEntity() : BaseOperation(ENTITY_ADD) {}
        hkEntity* m_entity;  // +0x4. Name src: FNV PDB
        int m_activation;    // +0x8 (hkEntityActivation). Name src: FNV PDB
    };
    // Type location src: inferred.
    struct RemoveEntity : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE RemoveEntity() : BaseOperation(ENTITY_REMOVE) {}
        hkEntity* m_entity;  // +0x4. Name src: FNV PDB
    };
    // Type location src: inferred.
    struct AddPhantom : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE AddPhantom() : BaseOperation(PHANTOM_ADD) {}
        hkPhantom* m_phantom;  // +0x4. Name src: FNV PDB
    };
    // Type location src: inferred.
    struct RemovePhantom : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE RemovePhantom() : BaseOperation(PHANTOM_REMOVE) {}
        hkPhantom* m_phantom;  // +0x4. Name src: FNV PDB
    };
    // Type location src: inferred.
    struct AddAction : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE AddAction() : BaseOperation(ACTION_ADD) {}
        hkAction* m_action;  // +0x4. Name src: FNV PDB
    };
    // Type location src: inferred.
    struct RemoveAction : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE RemoveAction() : BaseOperation(ACTION_REMOVE) {}
        hkAction* m_action;  // +0x4. Name src: FNV PDB
    };
    // Type location src: inferred.
    struct AddConstraint : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE AddConstraint() : BaseOperation(CONSTRAINT_ADD) {}
        hkConstraintInstance* m_constraint;  // +0x4. Name src: FNV PDB
    };
    // Type location src: inferred.
    struct RemoveConstraint : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE RemoveConstraint() : BaseOperation(CONSTRAINT_REMOVE) {}
        hkConstraintInstance* m_constraint;  // +0x4. Name src: FNV PDB
    };
    // Type location src: inferred.
    struct MergeIslands : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE MergeIslands() : BaseOperation(ISLAND_MERGE) {}
        hkEntity* m_entities[2];  // +0x4. Name src: FNV PDB
    };
    // Type location src: inferred.
    struct SetWorldObjectShape : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE SetWorldObjectShape() : BaseOperation(WORLD_OBJECT_SET_SHAPE) {}
        hkWorldObject* m_worldObject;  // +0x4. Name src: FNV PDB
        const hkShape* m_shape;        // +0x8. Name src: FNV PDB
    };
    // Type location src: inferred.
    struct ReintegrateAndRecollideEntityBatch : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE ReintegrateAndRecollideEntityBatch() : BaseOperation(ENTITY_BATCH_REINTEGRATE_AND_RECOLLIDE) {}
        hkEntity** m_entities;   // +0x4. Name src: FNV PDB
        hkUint16 m_numEntities;  // +0x8. Name src: FNV PDB
    };
    // Type location src: inferred.
    struct UpdateMovedBodyInfo : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE UpdateMovedBodyInfo() : BaseOperation(UPDATE_MOVED_BODY_INFO) {}
        hkEntity* m_entity;  // +0x4. Name src: FNV PDB
    };
    // Name src: EXE.
    // Type location src: inferred.
    struct UpdateFilterOnEntity : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE UpdateFilterOnEntity() : BaseOperation(UPDATE_FILTER_ENTITY) {}
        hkEntity* m_entity;                  // +0x4. Name src: FNV PDB
        hkEnum<hkUpdateCollisionFilterOnEntityMode, hkUint8> m_collisionFilterUpdateMode;  // +0x8. Name src: FNV PDB
        hkEnum<hkUpdateCollectionFilterMode, hkUint8> m_updateShapeCollections;  // +0x9. Name src: FNV PDB
        hkUint32 m_pad;  // +0xC. : no reader; Name src: inferred
    };
    // Type location src: inferred.
    struct UpdateFilterOnPhantom : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE UpdateFilterOnPhantom() : BaseOperation(UPDATE_FILTER_PHANTOM) {}
        hkPhantom* m_phantom;                // +0x4. Name src: FNV PDB
        hkEnum<hkUpdateCollectionFilterMode, hkUint8> m_updateShapeCollections;  // +0x8. Name src: FNV PDB
    };
    // Layout read off hkPhantom::updateBroadPhase. Name src: TH1 PDB.
    // Type location src: inferred.
    struct UpdatePhantomBP : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE UpdatePhantomBP() : BaseOperation(PHANTOM_UPDATE_BROAD_PHASE) {}
        hkPhantom* m_phantom;  // +0x4. Name src: FNV PDB
        hkAabb* m_aabb;        // +0x8. Name src: FNV PDB
    };
    // Layout read off hkWorld::activateRegion. Name src: TH1 PDB.
    // Type location src: inferred.
    struct ActivateRegion : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE ActivateRegion() : BaseOperation(ACTIVATE_REGION) {}
        hkAabb* m_aabb;  // +0x4. Name src: FNV PDB
    };
    // Name src: EXE.
    // Type location src: inferred.
    struct SetRigidBodyMotionType : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE SetRigidBodyMotionType() : BaseOperation(RIGIDBODY_SET_MOTION_TYPE) {}
        hkRigidBody* m_rigidBody;                // +0x4. Name src: FNV PDB
        hkEnum<hkMotion::MotionType, hkUint8> m_motionType;                    // +0x8 (hkMotion::MotionType). Name src: FNV PDB
        hkEnum<hkEntityActivation, hkUint8> m_activation;                    // +0x9 (hkEntityActivation). Name src: FNV PDB
        hkEnum<hkUpdateCollisionFilterOnEntityMode, hkUint8> m_collisionFilterUpdateMode;     // +0xA (hkUpdateCollisionFilterOnEntityMode). Name src: FNV PDB
        int m_unused0C;  // +0xC. Name src: inferred
    };
    // Type location src: inferred.
    struct AddEntityBatch : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE AddEntityBatch() : BaseOperation(ENTITY_BATCH_ADD) {}
        hkEntity** m_entities;  // +0x4. Name src: FNV PDB
        hkUint16 m_numEntities;  // +0x8. Name src: FNV PDB
        hkEnum<hkEntityActivation, hkUint8> m_activation;  // +0xA. Name src: FNV PDB
    };
    // Type location src: inferred.
    struct RemoveEntityBatch : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE RemoveEntityBatch() : BaseOperation(ENTITY_BATCH_REMOVE) {}
        hkEntity** m_entities;  // +0x4. Name src: FNV PDB
        hkUint16 m_numEntities;  // +0x8. Name src: FNV PDB
    };
    // Type location src: inferred.
    struct AddPhantomBatch : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE AddPhantomBatch() : BaseOperation(PHANTOM_BATCH_ADD) {}
        hkPhantom** m_phantoms;  // +0x4. Name src: FNV PDB
        hkUint16 m_numPhantoms;  // +0x8. Name src: FNV PDB
    };
    // Type location src: inferred.
    struct RemovePhantomBatch : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE RemovePhantomBatch() : BaseOperation(PHANTOM_BATCH_REMOVE) {}
        hkPhantom** m_phantoms;  // +0x4. Name src: FNV PDB
        hkUint16 m_numPhantoms;  // +0x8. Name src: FNV PDB
    };
    // Type location src: inferred.
    struct UpdateEntityBP : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE UpdateEntityBP() : BaseOperation(ENTITY_UPDATE_BROAD_PHASE) {}
        hkEntity* m_entity;  // +0x4. Name src: FNV PDB
    };
    // Type location src: inferred.
    struct AddReference : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE AddReference() : BaseOperation(WORLD_OBJECT_ADD_REFERENCE) {}
        hkWorldObject* m_worldObject;  // +0x4. Name src: FNV PDB
    };
    // Type location src: inferred.
    struct RemoveReference : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE RemoveReference() : BaseOperation(WORLD_OBJECT_REMOVE_REFERENCE) {}
        hkWorldObject* m_worldObject;  // +0x4. Name src: FNV PDB
    };
    // Type location src: inferred.
    struct ActivateEntity : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE ActivateEntity() : BaseOperation(ACTIVATE_ENTITY) {}
        hkEntity* m_entity;  // +0x4. Name src: FNV PDB
    };
    // Type location src: inferred.
    struct DeactivateEntity : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE DeactivateEntity() : BaseOperation(DEACTIVATE_ENTITY) {}
        hkEntity* m_entity;  // +0x4. Name src: FNV PDB
    };
    // Type location src: inferred.
    struct UserCallbackOperation : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE UserCallbackOperation() : BaseOperation(USER_CALLBACK) {}
        UserCallback* m_userCallback;  // +0x4. Name src: FNV PDB
        void* m_userData;  // +0x8. Name src: FNV PDB
    };
    // Type location src: inferred.
    struct UpdateFilterOnWorld : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE UpdateFilterOnWorld() : BaseOperation(UPDATE_FILTER_WORLD) {}
        hkEnum<hkUpdateCollisionFilterOnWorldMode, hkUint8> m_collisionFilterUpdateMode;  // +0x1. Name src: FNV PDB
        hkEnum<hkUpdateCollectionFilterMode, hkUint8> m_updateShapeCollections;  // +0x2. Name src: FNV PDB
    };
    // Type location src: inferred.
    struct SetRigidBodyPositionAndRotation : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE SetRigidBodyPositionAndRotation() : BaseOperation(RIGIDBODY_SET_POSITION_AND_ROTATION) {}
        hkRigidBody* m_rigidBody;  // +0x4. Name src: FNV PDB
        hkVector4* m_positionAndRotation;  // +0x8. Name src: FNV PDB
    };
    // Type location src: inferred.
    struct SetRigidBodyLinearVelocity : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE SetRigidBodyLinearVelocity() : BaseOperation(RIGIDBODY_SET_LINEAR_VELOCITY) {}
        hkRigidBody* m_rigidBody;  // +0x4. Name src: FNV PDB
        hkReal m_linearVelocity[3];  // +0x8. Name src: FNV PDB
    };
    // Type location src: inferred.
    struct SetRigidBodyAngularVelocity : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE SetRigidBodyAngularVelocity() : BaseOperation(RIGIDBODY_SET_ANGULAR_VELOCITY) {}
        hkRigidBody* m_rigidBody;  // +0x4. Name src: FNV PDB
        hkReal m_angularVelocity[3];  // +0x8. Name src: FNV PDB
    };
    // Type location src: inferred.
    struct ApplyRigidBodyLinearImpulse : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE ApplyRigidBodyLinearImpulse() : BaseOperation(RIGIDBODY_APPLY_LINEAR_IMPULSE) {}
        hkRigidBody* m_rigidBody;  // +0x4. Name src: FNV PDB
        hkReal m_linearImpulse[3];  // +0x8. Name src: FNV PDB
    };
    // Type location src: inferred.
    struct ApplyRigidBodyPointImpulse : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE ApplyRigidBodyPointImpulse() : BaseOperation(RIGIDBODY_APPLY_POINT_IMPULSE) {}
        hkRigidBody* m_rigidBody;  // +0x4. Name src: FNV PDB
        hkVector4* m_pointAndImpulse;  // +0x8. Name src: FNV PDB
    };
    // Type location src: inferred.
    struct ApplyRigidBodyAngularImpulse : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE ApplyRigidBodyAngularImpulse() : BaseOperation(RIGIDBODY_APPLY_ANGULAR_IMPULSE) {}
        hkRigidBody* m_rigidBody;  // +0x4. Name src: FNV PDB
        hkReal m_angularImpulse[3];  // +0x8. Name src: FNV PDB
    };
    // Queue slot: storage for the largest operation.
    // Type location src: inferred.
    struct BiggestOperation : public BaseOperation
    {
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE BiggestOperation() : BaseOperation(OPERATION_ID_ANY) {}
#ifdef VIBLIVION  // must hold the largest operation, whose four slots may be pointers
        hkUlong dummy[4];  // +0x8. Name src: inferred
#else
        int dummy[4];  // +0x4. Name src: inferred
#endif
    };
}

class hkWorld;

// Type location src: TDU PDB.
class hkWorldOperationQueue
{
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_WORLD, hkWorldOperationQueue)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008D87A0 XB1.2.1 0x827EF5E0 PC1.2 0x007309E0 PC1.1 0x007C1C70 PC1.0 0x007C1BF0 XB1.0 ?.
    hkWorldOperationQueue(hkWorld* world);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008D87E0 XB1.2.1 ? PC1.2 0x00730A20 PC1.1 0x007C1CB0 PC1.0 0x007C1C30 XB1.0 ?.
    ~hkWorldOperationQueue();
    void queueOperation(const hkWorldOperation::BaseOperation& operation);
    void executeAllPending();  // 0x008D8BF0

    hkArray<hkWorldOperation::BiggestOperation> m_pending;  // +0x0. Name src: inferred
    hkWorld* m_world;  // +0xC. Name src: inferred
    hkCriticalSection m_criticalSection;  // +0x10 (spin count 4000). Name src: inferred
};

#endif
