// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkAgent1nMachine.obj).
// (hkAgent1nMachine_Create ...). Name src: TDU PDB publics.

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/string/hkString.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCollisionAgent.h>
#include <hkcollide/agent/hkCollisionQualityInfo.h>
#include <hkcollide/agent/hkContactMgr.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>
#include <hkcollide/agent/hkShapeCollectionFilter.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/shape/collection/hkShapeCollection.h>
#include <hkcollide/shape/Convex/hkConvexShape.h>
#include <hkinternal/collide/agent3/hkAgent3.h>
#include <hkinternal/collide/agent3/machine/1n/hkAgent1nTrack.h>
#include <hkmath/basetypes/hkMotionState.h>
#include <hkmath/linear/hkSweptTransformUtil.h>
#include <hkmath/linear/hkVector4Util.h>
#include <hkcollide/agent/hkProcessCdPoint.h>

#ifdef VIBLIVION  // agent streams are copied in 16-byte blocks (hkString::memCpy16)
static_assert((sizeof(hkAgent1nMachinePaddedEntry) & 15) == 0, "hkAgent1nMachinePaddedEntry must be a multiple of 16 bytes");
static_assert((sizeof(hkAgent1nMachineTimEntry) & 15) == 0, "hkAgent1nMachineTimEntry must be a multiple of 16 bytes");
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00934270 XB1.2.1 0x8285D128 PC1.2 0x0078C590 PC1.1 0x008271A0 PC1.0 0x00827120 XB1.0 ?.
// Starts the track with one sector holding only the STREAM_END entry.
void HK_CALL hkAgent1nMachine_Create(hkAgent1nTrack& track)
{
    track.clear();
    track.expandOne();
    hkAgent1nSector* sector = new hkAgent1nSector;
    track[0] = sector;
    hkAgent1nMachinePaddedEntry* entry = reinterpret_cast<hkAgent1nMachinePaddedEntry*>(sector->getBegin());
    entry->m_size = sizeof(hkAgent1nMachinePaddedEntry);
    entry->m_streamCommand = hkAgent3::STREAM_END;
    entry->m_shapeKey = 0xFFFFFFFF;
    sector->m_bytesAllocated = sizeof(hkAgent1nMachinePaddedEntry);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00933E10 XB1.2.1 ? PC1.2 0x0078C130 PC1.1 0x00826D40 PC1.0 0x00826CC0 XB1.0 ?.
// Walks every entry of every
// sector until STREAM_END, resetting the time of impact of the TIM-carrying entries and forwarding to the agent's invalidateTim.
void HK_CALL hkAgent1nMachine_InvalidateTim(hkAgent1nTrack& track, hkCollisionInput& input)
{
    int nextSector = 1;
    hkAgent1nSector* sector = track[0];
    hkAgentEntry* entry = static_cast<hkAgentEntry*>(sector->getBegin());
    hkAgentEntry* end = static_cast<hkAgentEntry*>(sector->getEnd());
    for (;;)
    {
        do
        {
            hkAgentEntry* current = entry;
            void* agentData;
            switch (current->m_streamCommand)
            {
            case 2:
            case 3:
            case 6:
                agentData = static_cast<hkAgent1nMachinePaddedEntry*>(entry) + 1;
                {
                    entry = hkAddByteOffset(entry, entry->m_size);
                    hkAgent3::InvalidateTimFunc function = input.m_dispatcher->getAgent3InvalidateTimFunc(current->m_agentType);
                    if (function)
                    {
                        function(current, agentData, input);
                    }
                }
                break;
            case 4:
            case 5:
                agentData = static_cast<hkAgent1nMachineTimEntry*>(entry) + 1;
                static_cast<hkAgent1nMachineTimEntry*>(entry)->m_timeOfSeparatingNormal = -1.0f;
                (&static_cast<hkAgent1nMachineTimEntry*>(entry)->m_separatingNormal)->setZero4();
                {
                    entry = hkAddByteOffset(entry, entry->m_size);
                    hkAgent3::InvalidateTimFunc function = input.m_dispatcher->getAgent3InvalidateTimFunc(current->m_agentType);
                    if (function)
                    {
                        function(current, agentData, input);
                    }
                }
                break;
            case 0:
                entry = hkAddByteOffset(entry, entry->m_size);
                break;
            case 1:
                return;
            }
        }
        while (entry < end);
        sector = track[nextSector++];
        entry = static_cast<hkAgentEntry*>(sector->getBegin());
        end = static_cast<hkAgentEntry*>(sector->getEnd());
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00933EE0 XB1.2.1 ? PC1.2 0x0078C200 PC1.1 0x00826E10 PC1.0 0x00826D90 XB1.0 ?.
// Same walk; a TIM stamped at oldTime moves to newTime, any other is invalidated.
void HK_CALL hkAgent1nMachine_WarpTime(hkAgent1nTrack& track, float oldTime, float newTime, hkCollisionInput& input)
{
    int nextSector = 1;
    hkAgent1nSector* sector = track[0];
    hkAgentEntry* entry = static_cast<hkAgentEntry*>(sector->getBegin());
    for (;;)
    {
        hkAgentEntry* end = static_cast<hkAgentEntry*>(sector->getEnd());
        do
        {
            hkAgentEntry* current = entry;
            void* agentData;
            switch (current->m_streamCommand)
            {
            case 2:
            case 3:
            case 6:
                agentData = static_cast<hkAgent1nMachinePaddedEntry*>(entry) + 1;
                {
                    entry = hkAddByteOffset(entry, entry->m_size);
                    hkAgent3::WarpTimeFunc function = input.m_dispatcher->getAgent3WarpTimeFunc(current->m_agentType);
                    if (function)
                    {
                        function(current, agentData, oldTime, newTime, input);
                    }
                }
                break;
            case 4:
            case 5:
                {
                    float& time = static_cast<hkAgent1nMachineTimEntry*>(entry)->m_timeOfSeparatingNormal;
                    agentData = static_cast<hkAgent1nMachineTimEntry*>(entry) + 1;
                    if (time == oldTime)
                    {
                        time = newTime;
                    }
                    else
                    {
                        time = -1.0f;
                    }
                }
                {
                    entry = hkAddByteOffset(entry, entry->m_size);
                    hkAgent3::WarpTimeFunc function = input.m_dispatcher->getAgent3WarpTimeFunc(current->m_agentType);
                    if (function)
                    {
                        function(current, agentData, oldTime, newTime, input);
                    }
                }
                break;
            case 0:
                entry = hkAddByteOffset(entry, entry->m_size);
                break;
            case 1:
                return;
            }
        }
        while (entry < end);
        sector = track[nextSector++];
        entry = static_cast<hkAgentEntry*>(sector->getBegin());
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00934090 XB1.2.1 ? PC1.2 0x0078C3B0 PC1.1 0x00826FC0 PC1.0 0x00826F40 XB1.0 ?.
void* HK_CALL hkAgent1nMachine_UpdateShapeCollectionFilterVisitor(hkAgent1nMachine_VisitorInput& vin, hkAgent1nMachineEntry* entry, void* agentData)
{
    const hkShapeKey shapeKey = entry->m_shapeKey;
    if (vin.m_input->m_filter->isCollisionEnabled(*vin.m_input, *vin.m_bodyA, *vin.m_bodyB,
        *vin.m_shapeCollection, shapeKey) && entry->m_streamCommand != hkAgent3::STREAM_NULL)
    {
        return reinterpret_cast<char*>(entry) + entry->m_size;
    }
    if (entry->m_streamCommand == hkAgent3::STREAM_NULL)
    {
        return reinterpret_cast<char*>(entry) + entry->m_size;
    }
    vin.m_input->m_dispatcher->getAgent3DestroyFunc(entry->m_agentType)(entry, agentData, vin.m_contactMgr);
    return entry;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00934DA0 XB1.2.1 ? PC1.2 0x0078D0C0 PC1.1 0x00827CD0 PC1.0 0x00827C50 XB1.0 ?.
void HK_CALL hkAgent1nMachine_UpdateShapeCollectionFilter(hkAgent1nTrack& track, hkAgent1nMachine_VisitorInput* input)
{
    hkAgent1nMachine_VisitAllAgents(track, input, hkAgent1nMachine_UpdateShapeCollectionFilterVisitor);
}

hkResult HK_CALL hkCalcMultiPenetrationDepth(const hkTransform& transformA, const hkConvexShape* shapeA, const hkConvexShape** shapeBs, int numShapeBs, const hkTransform& aTb, hkContactPoint** pointsOut);

/* result of checking a potential contact against one representative contact (Name src: Havok 5) */
// Type location src: inferred.
enum hkContactPairCompare { HK_CONTACT_PAIR_NO_CONFLICT, HK_CONTACT_PAIR_CONFLICT, HK_CONTACT_PAIR_REJECT_NEW };
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static HK_FORCE_INLINE hkContactPairCompare contactPointIsValid(hkReal radiusA, const hkContactPoint& pointToCheck, const hkCollisionQualityInfo& qi, hkReal radiusB, const hkProcessCdPoint& referenceCdPoint)
{
    const hkContactPoint* referencePoint = &referenceCdPoint.m_contact;
    hkVector4 diff;
    diff.setSub4(referencePoint->getPosition(), pointToCheck.getPosition());
    hkVector4 dots;
    hkVector4Util::dot3_3vs3(pointToCheck.getSeparatingNormal(), diff, referencePoint->getSeparatingNormal(), diff, pointToCheck.getSeparatingNormal(), referencePoint->getSeparatingNormal(), dots);
    hkReal d0 = -dots(1);
    hkReal d1 = dots(0);
    hkReal n0n1 = dots(2);
    d0 += (n0n1 - 1.0f) * radiusA;
    d1 += (n0n1 - 1.0f) * radiusA;
    hkReal radiusSum = radiusA + radiusB;
    if (d0 > radiusSum)
    {
        return HK_CONTACT_PAIR_NO_CONFLICT;
    }
    if (n0n1 > 0.9999f && referenceCdPoint.m_contactPointId == 0xffff)
    {
        return HK_CONTACT_PAIR_NO_CONFLICT;
    }
    const hkReal dist0 = pointToCheck.getSeparatingNormal()(3);
    const hkReal dist1 = referenceCdPoint.m_contact.getSeparatingNormal()(3);
    if (referenceCdPoint.m_contactPointId == 0xffff && n0n1 < 0.8f && d0 + d1 < 0.1f && dist0 + dist1 < -radiusSum * 2.0f)
    {
        return HK_CONTACT_PAIR_CONFLICT;
    }
    hkReal minDeltaDistanceToAcceptNewPoint = 0.0f;
    if (referenceCdPoint.m_contactPointId != 0xffff)
    {
        minDeltaDistanceToAcceptNewPoint = qi.m_keepContact * 0.05f;
    }
    if (pointToCheck.getSeparatingNormal()(3) <= referencePoint->getSeparatingNormal()(3) - minDeltaDistanceToAcceptNewPoint)
    {
        return HK_CONTACT_PAIR_NO_CONFLICT;
    }
    return HK_CONTACT_PAIR_REJECT_NEW;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00934300 XB1.2.1 0x8285D210 PC1.2 0x0078C620 PC1.1 0x00827230 PC1.0 0x008271B0 XB1.0 ?.
void HK_CALL hkAgent1nMachine_Weld(hkAgent3Input& input, const hkShapeCollection* shapeCollection, hkProcessCollisionOutput& output)
{
    int numConflictContacts = 0;
    hkUint16 conflictContacts[256];
    hkContactPointId newIds[256];
    hkShapeCollection::ShapeBuffer shapeBuffer;
    hkProcessCollisionOutput::PotentialInfo* potentialContacts = output.m_potentialContacts;
    {
        const hkConvexShape* shapeA = static_cast<const hkConvexShape*>(input.m_bodyA->getShape());
        hkProcessCollisionOutput::ContactRef* contactRefPtr = &potentialContacts->m_potentialContacts[0];
        for (int i = 0; contactRefPtr < potentialContacts->m_firstFreePotentialContact; i++, contactRefPtr++)
        {
            newIds[i] = 0xffff;
            hkProcessCdPoint* check = contactRefPtr->m_contactPoint;
            {
                hkBool hasConflict = false;
                for (hkProcessCdPoint** pref = &potentialContacts->m_representativeContacts[0]; pref < potentialContacts->m_firstFreeRepresentativeContact; pref++)
                {
                    hkProcessCdPoint* ref = *pref;
                    if (check != ref)
                    {
                        hkReal radiusB = 0.0f;
                        hkContactPairCompare result = contactPointIsValid(shapeA->getRadius(), check->m_contact, *input.m_input->m_collisionQualityInfo, radiusB, *ref);
                        if (result != HK_CONTACT_PAIR_NO_CONFLICT)
                        {
                            if (result == HK_CONTACT_PAIR_REJECT_NEW)
                            {
                                goto tryNextPoint;
                            }
                            hasConflict = true;
                        }
                    }
                }
                if (hasConflict)
                {
                    conflictContacts[numConflictContacts++] = hkUint16(i);
                }
            }
            {
                hkProcessCollisionOutput::ContactRef* toCommit = &potentialContacts->m_potentialContacts[i];
                hkAgent1nMachineEntry* entry = static_cast<hkAgent1nMachineEntry*>(toCommit->m_agentEntry);
                const hkShape* shape = shapeCollection->getChildShape(entry->m_shapeKey, shapeBuffer);
                hkCdBody modifiedBodyB(input.m_bodyB);
                modifiedBodyB.setShape(shape, entry->m_shapeKey);
                newIds[i] = input.m_contactMgr->addContactPoint(*input.m_bodyA, modifiedBodyB, *input.m_input, toCommit->m_contactPoint->m_contact);
                if (newIds[i] != 0xffff)
                {
                    input.m_contactMgr->reserveContactPoints(-1);
                }
            }
        tryNextPoint:;
        }
    }
    {
        hkCollisionDispatcher* dis = input.m_input->m_dispatcher;
        for (int a = 0; a < numConflictContacts; a++)
        {
            int i = conflictContacts[a];
            hkProcessCollisionOutput::ContactRef* cr = &potentialContacts->m_potentialContacts[i];
            dis->getAgent3CreateZombieFunc(cr->m_agentEntry->m_agentType)(cr->m_agentEntry, cr->m_agentData, 0xffff);
        }
    }
    while (numConflictContacts >= 2)
    {
        HK_TIMER_BEGIN("Conflicts", HK_NULL);
        int p0 = 0;
        int p1 = 1;
        {
            hkReal minDot = 2.0f;
            for (int a = 0; a < numConflictContacts; a++)
            {
                hkProcessCollisionOutput::ContactRef* refA = &potentialContacts->m_potentialContacts[conflictContacts[a]];
                const hkVector4* normalA = &refA->m_contactPoint->m_contact.getSeparatingNormal();
                for (int b = a + 1; b < numConflictContacts; b++)
                {
                    hkProcessCollisionOutput::ContactRef* refB = &potentialContacts->m_potentialContacts[conflictContacts[b]];
                    hkReal d = normalA->dot3(refB->m_contactPoint->m_contact.getSeparatingNormal());
                    if (d < minDot)
                    {
                        minDot = d; p0 = a; p1 = b;
                    }
                }
            }
        }
        {
            hkProcessCollisionOutput::ContactRef* ref0 = &potentialContacts->m_potentialContacts[conflictContacts[p0]];
            hkProcessCollisionOutput::ContactRef* ref1 = &potentialContacts->m_potentialContacts[conflictContacts[p1]];
            hkAgent1nMachineEntry* header0 = static_cast<hkAgent1nMachineEntry*>(ref0->m_agentEntry);
            hkAgent1nMachineEntry* header1 = static_cast<hkAgent1nMachineEntry*>(ref1->m_agentEntry);
            const hkConvexShape* shapeA = static_cast<const hkConvexShape*>(input.m_bodyA->getShape());
            if (!(hkBool)((input.m_input->m_dispatcher->m_hasAlternateType[shapeA->getType()] >> HK_SHAPE_CONVEX) & 1)) { break; }
            const hkConvexShape* shape0 = static_cast<const hkConvexShape*>(shapeCollection->getChildShape(header0->m_shapeKey, shapeBuffer));
            if (!(hkBool)((input.m_input->m_dispatcher->m_hasAlternateType[shape0->getType()] >> HK_SHAPE_CONVEX) & 1)) { break; }
            hkShapeCollection::ShapeBuffer shapeBuffer2;
            const hkConvexShape* shape1 = static_cast<const hkConvexShape*>(shapeCollection->getChildShape(header1->m_shapeKey, shapeBuffer2));
            if (!(hkBool)((input.m_input->m_dispatcher->m_hasAlternateType[shape1->getType()] >> HK_SHAPE_CONVEX) & 1)) { break; }
            const hkConvexShape* shapesB[2] = { shape0, shape1 };
            hkContactPoint* points[2] = { &ref0->m_contactPoint->m_contact, &ref1->m_contactPoint->m_contact };
            hkCalcMultiPenetrationDepth(input.m_bodyA->getTransform(), shapeA, shapesB, 2, input.m_aTb, points);
        }
        conflictContacts[p1] = conflictContacts[--numConflictContacts];
        conflictContacts[p0] = conflictContacts[--numConflictContacts];
        HK_TIMER_END();
    }
    if (numConflictContacts)
    {
        if (newIds[conflictContacts[0]] != 0xffff)
        {
            input.m_contactMgr->removeContactPoint(newIds[conflictContacts[0]]);
            newIds[conflictContacts[0]] = 0xffff;
            input.m_contactMgr->reserveContactPoints(1);
        }
    }
    {
        hkCollisionDispatcher* dis = input.m_input->m_dispatcher;
        hkProcessCollisionOutput::ContactRef* cr = potentialContacts->m_firstFreePotentialContact;
        int numPotential = int(cr - &potentialContacts->m_potentialContacts[0]);
        for (int i = numPotential - 1; i >= 0; i--)
        {
            cr--;
            hkContactPointId iContactPointId = newIds[i];
            if (iContactPointId != 0xffff)
            {
                dis->getAgent3CommitPotentialFunc(cr->m_agentEntry->m_agentType)(cr->m_agentEntry, cr->m_agentData, iContactPointId);
                cr->m_contactPoint->m_contactPointId = iContactPointId;
            }
            else
            {
                input.m_contactMgr->reserveContactPoints(-1);
                dis->getAgent3RemovePointFunc(cr->m_agentEntry->m_agentType)(cr->m_agentEntry, cr->m_agentData, iContactPointId);
                output.m_firstFreeContactPoint = output.m_firstFreeContactPoint - 1;
                *cr->m_contactPoint = *output.m_firstFreeContactPoint;
            }
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00934100 XB1.2.1 0x8285CF88 PC1.2 0x0078C420 PC1.1 0x00827030 PC1.0 0x00826FB0 XB1.0 ?.
// Destroys every agent of the stream,
// frees each sector and releases the track storage.
void HK_CALL hkAgent1nMachine_Destroy(hkAgent1nTrack& agentTrack, hkCollisionDispatcher* dispatcher, hkContactMgr* mgr)
{
    int nextSector = 1;
    hkAgent1nSector* sector = agentTrack[0];
    hkAgentEntry* end = static_cast<hkAgentEntry*>(sector->getEnd());
    hkAgentEntry* entry = static_cast<hkAgentEntry*>(sector->getBegin());
    for (;;)
    {
        hkAgentEntry* current = entry;
        switch (entry->m_streamCommand)
        {
        case hkAgent3::STREAM_CALL:
        case hkAgent3::STREAM_CALL_FLIPPED:
        case hkAgent3::STREAM_CALL_AGENT:
        {
            void* agentData = static_cast<hkAgent1nMachinePaddedEntry*>(entry) + 1;
            entry = hkAddByteOffset(entry, entry->m_size);
            dispatcher->getAgent3DestroyFunc(current->m_agentType)(current, agentData, mgr);
            break;
        }
        case hkAgent3::STREAM_CALL_WITH_TIM:
        case hkAgent3::STREAM_CALL_WITH_TIM_FLIPPED:
        {
            void* agentData = static_cast<hkAgent1nMachineTimEntry*>(entry) + 1;
            entry = hkAddByteOffset(entry, entry->m_size);
            dispatcher->getAgent3DestroyFunc(current->m_agentType)(current, agentData, mgr);
            break;
        }
        case hkAgent3::STREAM_NULL:
            entry = hkAddByteOffset(entry, entry->m_size);
            break;
        case hkAgent3::STREAM_END:
            goto endOfWhileLoop;
        }
        if (entry >= end)
        {
            delete sector;
            sector = agentTrack[nextSector++];
            end = static_cast<hkAgentEntry*>(sector->getEnd());
            entry = static_cast<hkAgentEntry*>(sector->getBegin());
        }
    }
endOfWhileLoop:
    delete sector;
    agentTrack.clearAndDeallocate();
}

// The two bodies and their transforms at the start of the step ( ). Name src: TH1 PDB.
// Type location src: inferred.
struct hkAgent1nMachineBodyTemp
{
    hkCdBody m_bodyA;  // +0x0. Name src: inferred
    hkCdBody m_bodyB;  // +0x10. Name src: inferred
    hkTransform m_transA;  // +0x20. Name src: inferred
    hkTransform m_transB;  // +0x60. Name src: inferred
};

void HK_CALL hkAgent1nMachine_Weld(hkAgent3Input& input, const hkShapeCollection* container, hkProcessCollisionOutput& output);



// Name src: TH1 PDB. Builds the agent input of.
// FUNCTION PC1.2.1 0x00933FC0 XB1.2.1 0x8285CE08 PC1.2 0x0078C2E0 PC1.1 0x00826EF0 PC1.0 0x00826E70 XB1.0 ?.
// Builds the agent input of
// the previous time step: both bodies at the start time of the step.
static void hkAgent1nMachine_initInputAtTime(const hkAgent3ProcessInput& in, hkAgent1nMachineBodyTemp& temp, hkAgent3Input& out)
{
    hkSweptTransformUtil::lerp2(static_cast<const hkMotionState*>(in.m_bodyA->getMotionState())->getSweptTransform(), in.m_input->m_stepInfo.m_startTime, temp.m_transA);
    hkSweptTransformUtil::lerp2(static_cast<const hkMotionState*>(in.m_bodyB->getMotionState())->getSweptTransform(), in.m_input->m_stepInfo.m_startTime, temp.m_transB);
    out.m_bodyA = &temp.m_bodyA;
    out.m_bodyB = &temp.m_bodyB;
    out.m_contactMgr = in.m_contactMgr;
    out.m_input = in.m_input;
    temp.m_bodyA.setShape(in.m_bodyA->getShape(), in.m_bodyA->getShapeKey());
    new (&temp.m_bodyA) hkCdBody(in.m_bodyA, &temp.m_transA);
    new (&temp.m_bodyB) hkCdBody(in.m_bodyB, &temp.m_transB);
    out.m_aTb.setMulInverseMul(temp.m_transA, temp.m_transB);
}

/* the input with both bodies swapped (the flipped agent sees the child shape as body A) */
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static HK_FORCE_INLINE void hkAgent1nMachine_flipInput(const hkAgent3ProcessInput& in, hkAgent3ProcessInput& out)
{
    out.m_bodyA = in.m_bodyB;
    out.m_bodyB = in.m_bodyA;
    out.m_input = in.m_input;
    out.m_contactMgr = in.m_contactMgr;
    out.m_linearTimInfo = in.m_linearTimInfo;
    out.m_linearTimInfo.neg3();
    out.m_aTb.setInverse(in.m_aTb);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00934DC0 XB1.2.1 0x8285DE30 PC1.2 0x0078D0E0 PC1.1 0x00827CF0 PC1.0 0x00827C70 XB1.0 ?.
// Merges the sorted stream of agent entries of a shape-collection pair with the sorted list of shape keys that are
// currently close (newKeys; HK_NULL keeps every entry): entries of vanished shapes are destroyed, entries of new shapes are created, the others are kept, and every
// surviving entry is processed through the dispatcher's agent functions. The stream is rewritten sector by sector.
void HK_CALL hkAgent1nMachine_Process(hkAgent1nTrack& agentTrack, const hkAgent3ProcessInput& input, const hkShapeCollection* shapeContainer, const hkUint32* newKeys, int numHits, hkProcessCollisionOutput& output)
{
    hkProcessCollisionOutput::PotentialInfo potentialContacts;
    hkProcessCollisionOutput::PotentialInfo* oldPotentialInfo = output.m_potentialContacts;
    if (oldPotentialInfo == HK_NULL && !shapeContainer->m_disableWelding)
    {
        potentialContacts.m_firstFreePotentialContact = &potentialContacts.m_potentialContacts[0];
        potentialContacts.m_firstFreeRepresentativeContact = &potentialContacts.m_representativeContacts[0];
        output.m_potentialContacts = &potentialContacts;
    }
    else
    {
        output.m_potentialContacts = HK_NULL;
    }

    hkCollisionDispatcher* dispatcher = input.m_input->m_dispatcher;
    hkCdBody modifiedBodyB(input.m_bodyB);
    const_cast<hkAgent3ProcessInput&>(input).m_bodyB = &modifiedBodyB;

    hkAgent1nSector* readSector = agentTrack[0];
    hkAgentEntry* readPtr = static_cast<hkAgentEntry*>(readSector->getBegin());
    void* readEnd = readSector->getEnd();
    int numTim = 0;
    int currentSectorIndex = 1;
    int writeIndex = 0;
    hkAgent1nSector* newSector = new hkAgent1nSector;
    bool prevInputInitialized = false;
    bool prevFlippedInputInitialized = false;
    hkAgent3Input prevInput;
    hkAgent3Input prevFlippedInput;
    hkAgent1nMachineBodyTemp prevTemp;
    hkAgent1nMachineBodyTemp prevFlippedTemp;
    hkShapeCollection::ShapeBuffer shapeBuffer;
    hkAgentEntry* writePtr = static_cast<hkAgentEntry*>(newSector->getBegin());

    for (;;)
    {
        hkAgent1nMachineEntry* entry = static_cast<hkAgent1nMachineEntry*>(writePtr);
        hkUint32 key;
        if (newKeys == HK_NULL)
        {
            // keep the entry
            hkAgent1nMachineEntry* readHeader = static_cast<hkAgent1nMachineEntry*>(readPtr);
            hkString::memCpy16(entry, readPtr, static_cast<hkUint8>(readPtr->m_size) >> 4);
            readPtr = hkAddByteOffset(readPtr, readPtr->m_size);
            key = readHeader->m_shapeKey;
        }
        else
        {
            hkAgent1nMachineEntry* readHeader = static_cast<hkAgent1nMachineEntry*>(readPtr);
            key = *newKeys;
            if (readHeader->m_shapeKey == key)
            {
                // the shape is still there: keep the entry
                hkString::memCpy16(entry, readPtr, static_cast<hkUint8>(readPtr->m_size) >> 4);
                readPtr = hkAddByteOffset(readPtr, readPtr->m_size);
                newKeys++;
            }
            else if (readHeader->m_shapeKey < key)
            {
                // the shape is gone: destroy the agent
                hkAgentData* data = ((readHeader->m_streamCommand & 0xe) == hkAgent3::STREAM_CALL_WITH_TIM) ? hkAddByteOffset<hkAgentData>(readHeader, sizeof(hkAgent1nMachineTimEntry)) : hkAddByteOffset<hkAgentData>(readHeader, sizeof(hkAgent1nMachinePaddedEntry));
                readPtr = hkAddByteOffset(readPtr, readHeader->m_size);
                hkContactMgr* mgr = input.m_contactMgr;
                dispatcher->getAgent3DestroyFunc(readHeader->m_agentType)(readHeader, data, mgr);
                goto next;
            }
            else
            {
                // a new shape: create an agent for it
                const hkCdBody* realBodyB = input.m_bodyB->getParent();
                const hkShapeCollectionFilter* filter = input.m_input->m_filter;
                if (filter->isCollisionEnabled(*input.m_input, *input.m_bodyA, *realBodyB, *shapeContainer, key))
                {
                    const hkShape* childShape = shapeContainer->getChildShape(key, shapeBuffer);
                    modifiedBodyB.setShape(childShape, key);
                    entry->m_shapeKey = key;
                    entry->m_agentType = (hkUint8)dispatcher->getAgent3Type(input.m_bodyA->getShape()->getType(), childShape->getType(), input.m_input->m_createPredictiveAgents);
                    entry->m_numContactPoints = 0;
                    const hkAgent3Input* createInput = &input;
                    int flipped = 0;
                    hkAgent3ProcessInput flippedInput;
                    if (dispatcher->getAgent3Symmetric(entry->m_agentType) == hkAgent3::IS_NOT_SYMMETRIC_AND_FLIPPED)
                    {
                        flipped = 1;
                        createInput = &flippedInput;
                        hkAgent1nMachine_flipInput(input, flippedInput);
                    }
                    if (dispatcher->getAgent3SepNormalFunc(entry->m_agentType) != HK_NULL)
                    {
                        entry->m_streamCommand = (hkUint8)(flipped + 4);
                        hkAgent1nMachineTimEntry* timEntry = static_cast<hkAgent1nMachineTimEntry*>(entry);
                        timEntry->m_timeOfSeparatingNormal = -1.0f;
                        timEntry->m_separatingNormal.setZero4();
                        hkAgentData* end = dispatcher->getAgent3CreateFunc(entry->m_agentType)(*createInput, entry, hkAddByteOffset<hkAgentData>(entry, sizeof(hkAgent1nMachineTimEntry)));
                        entry->m_size = (hkUint8)hkGetByteOffset(entry, end);
                    }
                    else
                    {
                        entry->m_streamCommand = (hkUint8)(flipped + 2);
                        hkAgentData* end = dispatcher->getAgent3CreateFunc(entry->m_agentType)(*createInput, entry, hkAddByteOffset<hkAgentData>(entry, sizeof(hkAgent1nMachinePaddedEntry)));
                        entry->m_size = (hkUint8)hkGetByteOffset(entry, end);
                    }
                }
                else
                {
                    entry->m_shapeKey = key;
                    entry->m_agentType = 0;
                    entry->m_numContactPoints = 0;
                    entry->m_streamCommand = hkAgent3::STREAM_NULL;
                    entry->m_size = sizeof(hkAgent1nMachinePaddedEntry);
                }
                newKeys++;
            }
        }

        switch (entry->m_streamCommand)
        {
        case hkAgent3::STREAM_CALL_AGENT:
            {
                const hkShape* childShape = shapeContainer->getChildShape(key, shapeBuffer);
                modifiedBodyB.setShape(childShape, key);
                hkCollisionAgent* agent = reinterpret_cast<hkCollisionAgent*>(static_cast<hkAgentEntry*>(entry)->m_userData);
                agent->processCollision(*input.m_bodyA, modifiedBodyB, *input.m_input, output);
                writePtr = static_cast<hkAgent1nMachinePaddedEntry*>(entry) + 1;
            }
            break;
        case hkAgent3::STREAM_CALL:
            {
                hkAgent1nMachineEntry* entry = static_cast<hkAgent1nMachineEntry*>(writePtr);
                const hkShape* childShape = shapeContainer->getChildShape(key, shapeBuffer);
                modifiedBodyB.setShape(childShape, key);
                writePtr = reinterpret_cast<hkAgentEntry*>(dispatcher->getAgent3ProcessFunc(entry->m_agentType)(input, entry, hkAddByteOffset<hkAgentData>(entry, sizeof(hkAgent1nMachinePaddedEntry)), HK_NULL, output));
                entry->m_size = (hkUint8)hkGetByteOffset(entry, writePtr);
            }
            break;
        case hkAgent3::STREAM_CALL_FLIPPED:
            {
                hkAgent3ProcessInput flippedInput;
                hkAgent1nMachine_flipInput(input, flippedInput);
                hkAgent1nMachineEntry* entry = static_cast<hkAgent1nMachineEntry*>(writePtr);
                const hkShape* childShape = shapeContainer->getChildShape(key, shapeBuffer);
                modifiedBodyB.setShape(childShape, key);
                hkReal oldToi = output.m_toi;
                hkProcessCdPoint* firstNew = output.m_firstFreeContactPoint;
                writePtr = reinterpret_cast<hkAgentEntry*>(dispatcher->getAgent3ProcessFunc(entry->m_agentType)(flippedInput, entry, hkAddByteOffset<hkAgentData>(entry, sizeof(hkAgent1nMachinePaddedEntry)), HK_NULL, output));
                entry->m_size = (hkUint8)hkGetByteOffset(entry, writePtr);
                while (firstNew < output.m_firstFreeContactPoint)
                {
                    firstNew->m_contact.getPosition().addMul4(firstNew->m_contact.getSeparatingNormal().getSimdAt(3), firstNew->m_contact.getSeparatingNormal());
                    firstNew->m_contact.getSeparatingNormal().neg3();
                    firstNew++;
                }
                if (oldToi != output.m_toi)
                {
                    output.m_toiContactPoint.getSeparatingNormal().neg3();
                }
            }
            break;
        case hkAgent3::STREAM_CALL_WITH_TIM_FLIPPED:
            {
                hkAgent3ProcessInput flippedInput;
                hkAgent1nMachine_flipInput(input, flippedInput);
                hkAgent1nMachineEntry* entry = static_cast<hkAgent1nMachineEntry*>(writePtr);
                hkAgent1nMachineTimEntry* timEntry = static_cast<hkAgent1nMachineTimEntry*>(entry);
                hkAgentData* data = hkAddByteOffset<hkAgentData>(entry, sizeof(hkAgent1nMachineTimEntry));
                hkReal distAtT1;
                if (timEntry->m_timeOfSeparatingNormal != flippedInput.m_input->m_stepInfo.m_startTime)
                {
                    const hkCollisionQualityInfo* qualityInfo = flippedInput.m_input->m_collisionQualityInfo;
                    if (!qualityInfo->m_useContinuousPhysics)
                    {
                        timEntry->m_timeOfSeparatingNormal = flippedInput.m_input->m_stepInfo.m_endTime;
                        distAtT1 = qualityInfo->m_minSeparation * 0.5f;
                        timEntry->m_separatingNormal.setZero4();
                        timEntry->m_separatingNormal(3) = distAtT1;
                        goto timFlippedProcess;
                    }
                    HK_TIMER_BEGIN("recalcT0", HK_NULL);
                    if (!prevFlippedInputInitialized)
                    {
                        prevFlippedInputInitialized = true;
                        hkAgent1nMachine_initInputAtTime(flippedInput, prevFlippedTemp, prevFlippedInput);
                    }
                    const hkShape* childShape = shapeContainer->getChildShape(key, shapeBuffer);
                    prevFlippedTemp.m_bodyA.setShape(childShape, key);
                    dispatcher->getAgent3SepNormalFunc(entry->m_agentType)(prevFlippedInput, data, timEntry->m_separatingNormal);
                    HK_TIMER_END();
                }
                timEntry->m_timeOfSeparatingNormal = flippedInput.m_input->m_stepInfo.m_endTime;
                distAtT1 = timEntry->m_separatingNormal(3) - flippedInput.m_linearTimInfo.dot4xyz1(timEntry->m_separatingNormal);
                if (distAtT1 >= flippedInput.m_input->m_tolerance)
                {
                    timEntry->m_separatingNormal(3) = distAtT1;
                    if (entry->m_numContactPoints == 0)
                    {
                        numTim++;
                        writePtr = hkAddByteOffset(entry, entry->m_size);
                    }
                    else
                    {
                        writePtr = reinterpret_cast<hkAgentEntry*>(dispatcher->getAgent3CleanupFunc(entry->m_agentType)(entry, data, flippedInput.m_contactMgr));
                        entry->m_size = (hkUint8)hkGetByteOffset(entry, writePtr);
                        numTim++;
                    }
                    break;
                }
                {
                timFlippedProcess:
                    flippedInput.m_distAtT1 = distAtT1;
                    const hkShape* childShape = shapeContainer->getChildShape(key, shapeBuffer);
                    modifiedBodyB.setShape(childShape, key);
                    hkProcessCdPoint* firstNew = output.m_firstFreeContactPoint;
                    hkReal oldToi = output.m_toi;
                    writePtr = reinterpret_cast<hkAgentEntry*>(dispatcher->getAgent3ProcessFunc(entry->m_agentType)(flippedInput, entry, data, &timEntry->m_separatingNormal, output));
                    entry->m_size = (hkUint8)hkGetByteOffset(entry, writePtr);
                    while (firstNew < output.m_firstFreeContactPoint)
                    {
                        firstNew->m_contact.getPosition().addMul4(firstNew->m_contact.getSeparatingNormal().getSimdAt(3), firstNew->m_contact.getSeparatingNormal());
                        firstNew->m_contact.getSeparatingNormal().neg3();
                        firstNew++;
                    }
                    if (oldToi != output.m_toi)
                    {
                        output.m_toiContactPoint.getSeparatingNormal().neg3();
                    }
                }
            }
            break;
        case hkAgent3::STREAM_CALL_WITH_TIM:
            {
                hkAgent1nMachineEntry* entry = static_cast<hkAgent1nMachineEntry*>(writePtr);
                hkAgent1nMachineTimEntry* timEntry = static_cast<hkAgent1nMachineTimEntry*>(entry);
                hkAgentData* data = hkAddByteOffset<hkAgentData>(entry, sizeof(hkAgent1nMachineTimEntry));
                hkReal distAtT1;
                if (timEntry->m_timeOfSeparatingNormal != input.m_input->m_stepInfo.m_startTime)
                {
                    const hkCollisionQualityInfo* qualityInfo = input.m_input->m_collisionQualityInfo;
                    if (!qualityInfo->m_useContinuousPhysics)
                    {
                        distAtT1 = qualityInfo->m_minSeparation * 0.1f;
                        timEntry->m_timeOfSeparatingNormal = input.m_input->m_stepInfo.m_endTime;
                        timEntry->m_separatingNormal.setZero4();
                        timEntry->m_separatingNormal(3) = distAtT1;
                        goto timProcess;
                    }
                    HK_TIMER_BEGIN("recalcT0", HK_NULL);
                    if (!prevInputInitialized)
                    {
                        prevInputInitialized = true;
                        hkAgent1nMachine_initInputAtTime(input, prevTemp, prevInput);
                    }
                    const hkShape* childShape = shapeContainer->getChildShape(key, shapeBuffer);
                    prevTemp.m_bodyB.setShape(childShape, key);
                    dispatcher->getAgent3SepNormalFunc(entry->m_agentType)(prevInput, data, timEntry->m_separatingNormal);
                    HK_TIMER_END();
                }
                timEntry->m_timeOfSeparatingNormal = input.m_input->m_stepInfo.m_endTime;
                distAtT1 = timEntry->m_separatingNormal(3) - input.m_linearTimInfo.dot4xyz1(timEntry->m_separatingNormal);
                if (distAtT1 >= input.m_input->m_tolerance)
                {
                    timEntry->m_separatingNormal(3) = distAtT1;
                    if (entry->m_numContactPoints == 0)
                    {
                        writePtr = hkAddByteOffset(entry, entry->m_size);
                    }
                    else
                    {
                        writePtr = reinterpret_cast<hkAgentEntry*>(dispatcher->getAgent3CleanupFunc(entry->m_agentType)(entry, data, input.m_contactMgr));
                        entry->m_size = (hkUint8)hkGetByteOffset(entry, writePtr);
                    }
                    numTim++;
                    break;
                }
            timProcess:
                {
                    const_cast<hkAgent3ProcessInput&>(input).m_distAtT1 = distAtT1;
                    const hkShape* childShape = shapeContainer->getChildShape(key, shapeBuffer);
                    modifiedBodyB.setShape(childShape, key);
                    writePtr = reinterpret_cast<hkAgentEntry*>(dispatcher->getAgent3ProcessFunc(entry->m_agentType)(input, entry, data, &timEntry->m_separatingNormal, output));
                    entry->m_size = (hkUint8)hkGetByteOffset(entry, writePtr);
                }
            }
            break;
        case hkAgent3::STREAM_NULL:
        case hkAgent3::STREAM_END:
            writePtr = static_cast<hkAgent1nMachinePaddedEntry*>(entry) + 1;
            break;
        }

    next:
        if (readPtr == readEnd)
        {
            delete readSector;
            if (currentSectorIndex >= agentTrack.getSize())
            {
                break;
            }
            readSector = agentTrack[currentSectorIndex];
            readPtr = static_cast<hkAgentEntry*>(readSector->getBegin());
            readEnd = readSector->getEnd();
            currentSectorIndex++;
        }
        const int used = hkGetByteOffsetInt(newSector->getBegin(), writePtr);
        if (used + static_cast<hkUint8>(readPtr->m_size) > newSector->getCapacity() - hkAgent3::MAX_MEMORY_INCREASE)
        {
            newSector->m_bytesAllocated = used;
            if (writeIndex >= currentSectorIndex)
            {
                agentTrack.expandAt(currentSectorIndex, 1);
                currentSectorIndex++;
            }
            agentTrack[writeIndex] = newSector;
            writeIndex++;
            newSector = new hkAgent1nSector;
            writePtr = static_cast<hkAgentEntry*>(newSector->getBegin());
        }
    }

    newSector->m_bytesAllocated = hkGetByteOffsetInt(newSector->getBegin(), writePtr);
    agentTrack.setSize(writeIndex + 1);
    agentTrack[writeIndex] = newSector;
    HK_MONITOR_ADD_VALUE("numTim", (float)numTim, HK_MONITOR_TYPE_INT);
    const_cast<hkAgent3ProcessInput&>(input).m_bodyB = modifiedBodyB.getParent();
    hkProcessCollisionOutput::PotentialInfo* welding = output.m_potentialContacts;
    if (welding != HK_NULL)
    {
        if (welding->m_firstFreePotentialContact > &welding->m_potentialContacts[0])
        {
            HK_TIMER_BEGIN("Welding", HK_NULL);
            hkAgent1nMachine_Weld(const_cast<hkAgent3ProcessInput&>(input), shapeContainer, output);
            HK_TIMER_END();
        }
    }
    output.m_potentialContacts = oldPotentialInfo;
}

// Name src: TDU PDB. Rebuilds the stream sector by sector: every entry is copied into the output.
// FUNCTION PC1.2.1 0x00934990 XB1.2.1 0x8285D9A0 PC1.2 0x0078CCB0 PC1.1 0x008278C0 PC1.0 0x00827840 XB1.0 ?.
// Rebuilds the stream sector by sector: every entry is copied into the output
// sector and its visitor result (the new end of the entry's data) becomes the write position; a finished input sector is recycled as
// the next output sector, a full output sector (more than 0x1A0 bytes) is inserted into the track before the unread ones.
void HK_CALL hkAgent1nMachine_VisitAllAgents(hkAgent1nTrack& track, hkAgent1nMachine_VisitorInput* input, hkAgent1nMachine_VisitorFunc visitor)
{
	hkCdBody child(input->m_bodyB);
	hkAgent1nSector* srcSector = track[0];
	char* src = static_cast<char*>(srcSector->getBegin());
	char* srcEnd = static_cast<char*>(srcSector->getEnd());
	int inIdx = 1;
	int outIdx = 0;
	hkAgent1nSector* spare = HK_NULL;
	hkAgent1nSector* newSector = new hkAgent1nSector;
	char* dst = static_cast<char*>(newSector->getBegin());

	for (;;)
	{
		char* entryStart = src;
		hkString::memCpy16(dst, src, static_cast<hkUint8>(src[3]) >> 4);
		src += static_cast<hkUint8>(src[3]);

		hkAgent1nMachineEntry* entry = reinterpret_cast<hkAgent1nMachineEntry*>(dst);
		const hkUint32 key = reinterpret_cast<hkAgent1nMachineEntry*>(entryStart)->m_shapeKey;
		hkAgent1nMachine_VisitorInput vin = *input;
		int agentOffset = sizeof(hkAgent1nMachinePaddedEntry);
		hkShapeCollection::ShapeBuffer buffer;

		switch (entry->m_streamCommand)
		{
		case hkAgent3::STREAM_CALL_WITH_TIM_FLIPPED:
			agentOffset = sizeof(hkAgent1nMachineTimEntry);
		case hkAgent3::STREAM_CALL_FLIPPED:
			{
				const hkShape* childShape = input->m_shapeCollection->getChildShape(key, buffer);
				child.setShape(childShape, key);
				vin.m_bodyB = input->m_bodyA;
				vin.m_bodyA = &child;
				dst = static_cast<char*>(visitor(vin, entry, dst + agentOffset));
			}
			break;
		case hkAgent3::STREAM_CALL_WITH_TIM:
			agentOffset = sizeof(hkAgent1nMachineTimEntry);
		case hkAgent3::STREAM_CALL:
		case hkAgent3::STREAM_CALL_AGENT:
			child.setShape(input->m_shapeCollection->getChildShape(key, buffer), key);
		case hkAgent3::STREAM_NULL:
			{
				vin.m_bodyA = input->m_bodyA;
				vin.m_bodyB = &child;
				dst = static_cast<char*>(visitor(vin, entry, dst + agentOffset));
			}
			break;
		case hkAgent3::STREAM_END:
			dst += sizeof(hkAgent1nMachinePaddedEntry);
			break;
		}

		if (src == srcEnd)
		{
			if (spare)
			{
				delete spare;
			}
			spare = srcSector;
			if (inIdx >= track.getSize())
			{
				break;
			}
			srcSector = track[inIdx];
			src = static_cast<char*>(srcSector->getBegin());
			srcEnd = static_cast<char*>(srcSector->getEnd());
			inIdx++;
		}

		const int used = hkGetByteOffsetInt(newSector->getBegin(), dst);
		if (used + static_cast<hkUint8>(src[3]) > newSector->getCapacity() - hkAgent3::MAX_MEMORY_INCREASE)
		{
			newSector->m_bytesAllocated = used;
			if (outIdx >= inIdx)
			{
				track.expandAt(inIdx, 1);
				inIdx++;
			}
			track[outIdx] = newSector;
			outIdx++;
			if (spare)
			{
				newSector = spare;
				spare = HK_NULL;
			}
			else
			{
				newSector = new hkAgent1nSector;
			}
			dst = static_cast<char*>(newSector->getBegin());
		}
	}

	newSector->m_bytesAllocated = hkGetByteOffsetInt(newSector->getBegin(), dst);
	track.setSize(outIdx + 1);
	track[outIdx] = newSector;
	if (spare)
	{
		delete spare;
	}
}

// Copy assignment ( ).

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00934050 XB1.2.1 ? PC1.2 0x0078C370 PC1.1 0x00826F80 PC1.0 0x00826F00 XB1.0 ?.
