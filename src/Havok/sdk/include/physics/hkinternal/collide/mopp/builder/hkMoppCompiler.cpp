// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkMoppCompiler.obj).

#include <hkinternal/collide/mopp/builder/hkMoppCompiler.h>
#include <hkinternal/collide/mopp/builder/hkMoppDefaultCostFunction.h>
#include <hkinternal/collide/mopp/builder/hkMoppDefaultAssembler.h>
#include <hkinternal/collide/mopp/builder/hkMoppDefaultSplitter.h>
#include <hkinternal/collide/mopp/code/hkMoppCode.h>

#ifdef VIBLIVION
// Scratch: primitives, then 0x1000-node pools, sized for 64-bit nodes (retail assumed 0xF8/0xBC-byte nodes).
static const int kMoppNodePool = 0x1000;
static int MoppScratchSize(int aiNumPrimitives)
{
    return aiNumPrimitives * (int)sizeof(hkMoppCompilerPrimitive)
        + kMoppNodePool * (int)(sizeof(hkMoppTreeInternalNode) + sizeof(hkMoppTreeTerminal));
}
#endif

// FUNCTION PC1.2.1 0x00943800 XB1.2.1 ? PC1.2 0x0079BB80 PC1.1 0x00836790 PC1.0 0x00836690 XB1.0 ?.
// Name src: TDU PDB.
hkMoppCompiler::hkMoppCompiler(int meshType)
	: m_splitParams(meshType), m_costParams(meshType)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00943650 XB1.2.1 ? PC1.2 0x0079B9D0 PC1.1 0x008365E0 PC1.0 0x008364E0 XB1.0 ?.
void hkMoppCompiler::setSplitParams(const hkMoppSplitter::hkMoppSplitParams& params)
{
	m_splitParams = params;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00943680 XB1.2.1 ? PC1.2 0x0079BA00 PC1.1 0x00836610 PC1.0 0x00836510 XB1.0 ?.
void hkMoppCompiler::setCostParams(const hkMoppCostFunction::hkMoppSplitCostParams& params)
{
	m_costParams = params;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00943860 XB1.2.1 ? PC1.2 0x0079BBE0 PC1.1 0x008367F0 PC1.0 0x008366F0 XB1.0 ?.
void hkMoppCompiler::setAssemblerParams(const hkMoppAssembler::hkMoppAssemblerParams& params)
{
	m_assemblerParams.m_relativeFitToleranceOfInternalNodes = params.m_relativeFitToleranceOfInternalNodes;
	m_assemblerParams.m_absoluteFitToleranceOfTriangles = params.m_absoluteFitToleranceOfTriangles;
	m_assemblerParams.m_relativeFitToleranceOfTriangles = params.m_relativeFitToleranceOfTriangles;
	m_assemblerParams.m_absoluteFitToleranceOfAxisAlignedTriangles = params.m_absoluteFitToleranceOfAxisAlignedTriangles;
	m_assemblerParams.m_absoluteFitToleranceOfInternalNodes = params.m_absoluteFitToleranceOfInternalNodes;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009436B0 XB1.2.1 0x8286E400 PC1.2 0x0079BA30 PC1.1 0x00836640 PC1.0 0x00836540 XB1.0 ?.
int hkMoppCompiler::calculateRequiredBufferSize(hkMoppMediator* mediator)
{
#ifdef VIBLIVION
	return MoppScratchSize(mediator->getNumPrimitives() + m_splitParams.m_maxPrimitiveSplits);
#else
	return (mediator->getNumPrimitives() + m_splitParams.m_maxPrimitiveSplits + 0x1b400) << 4;
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009436D0 XB1.2.1 0x8286E500 PC1.2 0x0079BA50 PC1.1 0x00836660 PC1.0 0x00836560 XB1.0 ?.
hkMoppCode* hkMoppCompiler::compile(hkMoppMediator* mediator, char* buffer, int bufferSize)
{
	const int numPrimitives = mediator->getNumPrimitives() + m_splitParams.m_maxPrimitiveSplits;
	hkMoppCodeGenerator generator(numPrimitives * 12);
	hkMoppDefaultCostFunction costFunction(m_costParams);
	hkMoppDefaultAssembler assembler(m_assemblerParams, &generator, mediator);
#ifdef VIBLIVION
	const int required = MoppScratchSize(numPrimitives);
#else
	const int required = (mediator->getNumPrimitives() + m_splitParams.m_maxPrimitiveSplits + 0x1b400) << 4;
#endif
	char* memory = (char*)buffer;
	if (!memory || bufferSize < required)
	{
		memory = (char*)hkMemory::getInstance().allocate(required, HK_MEMORY_CLASS_MOPP);
	}
	hkMoppSplitter::hkMoppScratchArea scratch;
	scratch.m_internalNodes = (hkMoppTreeInternalNode*)(memory + numPrimitives * 16);
	scratch.m_primitiveInfos = (hkMoppCompilerPrimitive*)memory;
#ifdef VIBLIVION
	scratch.m_internalNodes = (hkMoppTreeInternalNode*)(memory + numPrimitives * sizeof(hkMoppCompilerPrimitive));
	scratch.m_terminals = (hkMoppTreeTerminal*)(scratch.m_internalNodes + kMoppNodePool);
#else
	scratch.m_terminals = (hkMoppTreeTerminal*)((char*)scratch.m_internalNodes + 0xf8000);
#endif
	mediator->getPrimitives((hkMoppCompilerPrimitive*)memory);
	hkMoppTreeNode* root;
	{
		hkMoppDefaultSplitter splitter;
		root = splitter.buildTree(mediator, &costFunction, &assembler, m_splitParams, scratch);
	}
	if (memory != buffer)
	{
		hkMemory::getInstance().deallocate(memory);
	}
	m_root = root;
	hkMoppCode* code = generator.compileCode();
	hkMoppAssembler* assemblerBase = &assembler;
	assemblerBase->getScaleInfo(root, &code->m_info);
	return code;
}

// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
hkMoppCompiler::~hkMoppCompiler()
{
}
