/*
 Declarations of the Xbox 360 kernel that XBDM uses and that the public SDK
 headers leave out. Only what XBDM needs is here. Structures name the fields
 XBDM reads; the rest of each structure is padding, so that every offset and
 size matches the kernel's.
 */

#ifndef _KERNEL_H
#define _KERNEL_H

#ifdef __cplusplus
extern "C" {
#endif

// Basic types

typedef long NTSTATUS;
typedef unsigned __int64 QWORD;

#define NT_SUCCESS(Status) (((NTSTATUS)(Status)) >= 0)

#define STATUS_SUCCESS					((NTSTATUS)0x00000000L)
#define STATUS_NO_MORE_ENTRIES			((NTSTATUS)0x8000001AL)
#define STATUS_UNSUCCESSFUL				((NTSTATUS)0xC0000001L)
#define STATUS_ACCESS_DENIED			((NTSTATUS)0xC0000022L)
#define STATUS_OBJECT_NAME_COLLISION	((NTSTATUS)0xC0000035L)
#define STATUS_NOT_SAME_DEVICE			((NTSTATUS)0xC00000D4L)

// Checks that only debug builds make. XBDM defines RtlAssert itself (dmbreak.c).
VOID __stdcall RtlAssert(LPCSTR FailedAssertion, LPCSTR FileName, ULONG LineNumber, PCHAR Message);
#ifdef _DEBUG
#define ASSERT(exp) if(!(exp)) RtlAssert(#exp, __FILE__, __LINE__, NULL)
#else
#define ASSERT(exp)
#endif

// Counted strings. The kernel names objects with 8-bit strings.
typedef struct _ANSI_STRING
{
	USHORT Length;
	USHORT MaximumLength;
	PCHAR Buffer;
} ANSI_STRING, *PANSI_STRING;

typedef struct _UNICODE_STRING
{
	USHORT Length;
	USHORT MaximumLength;
	PWSTR Buffer;
} UNICODE_STRING, *PUNICODE_STRING;

// Doubly linked lists

#define InitializeListHead(ListHead) ((ListHead)->Flink = (ListHead)->Blink = (ListHead))

#define RemoveEntryList(Entry) { \
	PLIST_ENTRY _Blink, _Flink; \
	_Flink = (Entry)->Flink; \
	_Blink = (Entry)->Blink; \
	_Blink->Flink = _Flink; \
	_Flink->Blink = _Blink; \
	}

#define InsertHeadList(ListHead, Entry) { \
	PLIST_ENTRY _Flink, _ListHead; \
	_ListHead = (ListHead); \
	_Flink = _ListHead->Flink; \
	(Entry)->Flink = _Flink; \
	(Entry)->Blink = _ListHead; \
	_Flink->Blink = (Entry); \
	_ListHead->Flink = (Entry); \
	}

#define InsertTailList(ListHead, Entry) { \
	PLIST_ENTRY _Blink, _ListHead; \
	_ListHead = (ListHead); \
	_Blink = _ListHead->Blink; \
	(Entry)->Flink = _ListHead; \
	(Entry)->Blink = _Blink; \
	_Blink->Flink = (Entry); \
	_ListHead->Blink = (Entry); \
	}

// Interrupt levels

#define PASSIVE_LEVEL	0
#define DISPATCH_LEVEL	2

// Objects and files

typedef struct _OBJECT_ATTRIBUTES
{
	HANDLE RootDirectory;
	PANSI_STRING ObjectName;
	ULONG Attributes;
} OBJECT_ATTRIBUTES, *POBJECT_ATTRIBUTES;

#define OBJ_CASE_INSENSITIVE	0x00000040L

// Object types, as NtQueryDirectoryObject reports them (four characters)
#define OBJ_TYP_SYMBLINK	0x626D7953 // "Symb"
#define OBJ_TYP_DEBUG		0x63706D64 // "dmpc"
#define OBJ_TYP_DIRECTORY	0x65726944 // "Dire"
#define OBJ_TYP_DEVICE		0x69766544 // "Devi"
#define OBJ_TYP_EVENT		0x76657645 // "Even"

typedef struct _IO_STATUS_BLOCK
{
	union
	{
		NTSTATUS Status;
		PVOID Pointer;
	} st;
	ULONG_PTR Information;
} IO_STATUS_BLOCK, *PIO_STATUS_BLOCK;

typedef VOID (NTAPI *PIO_APC_ROUTINE)(PVOID ApcContext, PIO_STATUS_BLOCK IoStatusBlock, ULONG Reserved);

typedef struct _FILE_NETWORK_OPEN_INFORMATION
{
	LARGE_INTEGER CreationTime;
	LARGE_INTEGER LastAccessTime;
	LARGE_INTEGER LastWriteTime;
	LARGE_INTEGER ChangeTime;
	LARGE_INTEGER AllocationSize;
	LARGE_INTEGER EndOfFile;
	ULONG FileAttributes;
} FILE_NETWORK_OPEN_INFORMATION, *PFILE_NETWORK_OPEN_INFORMATION;

typedef struct _FILE_BASIC_INFORMATION
{
	LARGE_INTEGER CreationTime;
	LARGE_INTEGER LastAccessTime;
	LARGE_INTEGER LastWriteTime;
	LARGE_INTEGER ChangeTime;
	ULONG FileAttributes;
} FILE_BASIC_INFORMATION, *PFILE_BASIC_INFORMATION;

typedef struct _FILE_RENAME_INFORMATION
{
	BOOLEAN ReplaceIfExists;
	HANDLE RootDirectory;
	ANSI_STRING FileName;
} FILE_RENAME_INFORMATION, *PFILE_RENAME_INFORMATION;

typedef struct _FILE_DISPOSITION_INFORMATION
{
	BOOLEAN DeleteFile;
} FILE_DISPOSITION_INFORMATION, *PFILE_DISPOSITION_INFORMATION;

// NtQueryInformationFile and NtSetInformationFile: what to read or change
typedef enum _FILE_INFORMATION_CLASS
{
	FileBasicInformation = 4,
	FileRenameInformation = 10,
	FileDispositionInformation = 13,
	FileEndOfFileInformation = 20,
	FileNetworkOpenInformation = 34
} FILE_INFORMATION_CLASS;

// NtCreateFile: what to do with the file
#define FILE_OPEN			0x00000001
#define FILE_CREATE			0x00000002
#define FILE_OVERWRITE_IF	0x00000005

// NtCreateFile options
#define FILE_SYNCHRONOUS_IO_NONALERT	0x00000020
#define FILE_DIRECTORY_FILE				0x00000001
#define FILE_NON_DIRECTORY_FILE			0x00000040

typedef struct _FILE_DIRECTORY_INFORMATION
{
	ULONG NextEntryOffset;
	ULONG FileIndex;
	LARGE_INTEGER CreationTime;
	LARGE_INTEGER LastAccessTime;
	LARGE_INTEGER LastWriteTime;
	LARGE_INTEGER ChangeTime;
	LARGE_INTEGER EndOfFile;
	LARGE_INTEGER AllocationSize;
	ULONG FileAttributes;
	ULONG FileNameLength;
	CHAR FileName[MAX_PATH];
} FILE_DIRECTORY_INFORMATION, *PFILE_DIRECTORY_INFORMATION; // 148

typedef enum _FS_INFORMATION_CLASS
{
	FileFsSizeInformation = 3
} FS_INFORMATION_CLASS;

typedef struct _FILE_FS_SIZE_INFORMATION
{
	LARGE_INTEGER TotalAllocationUnits;
	LARGE_INTEGER AvailableAllocationUnits;
	ULONG SectorsPerAllocationUnit;
	ULONG BytesPerSector;
} FILE_FS_SIZE_INFORMATION, *PFILE_FS_SIZE_INFORMATION;

// An entry of an object directory
typedef struct _OBJECT_DIRECTORY_INFORMATION
{
	ANSI_STRING Name;
	DWORD Type; // OBJ_TYP_*
	CHAR NameEx[MAX_PATH];
} OBJECT_DIRECTORY_INFORMATION, *POBJECT_DIRECTORY_INFORMATION; // 110

// The kernel's own structures (offsets in hexadecimal)

typedef struct _DISPATCHER_HEADER
{
	BYTE Type;
	BYTE Absolute;
	BYTE ProcessType;
	BYTE Inserted;
	LONG SignalState;
	LIST_ENTRY WaitListHead;
} DISPATCHER_HEADER; // 10

typedef struct _KEVENT
{
	DISPATCHER_HEADER Header;
} KEVENT, *PKEVENT;

typedef struct _KPROCESS
{
	DWORD ThreadListLock; // 00
	LIST_ENTRY ThreadListHead; // 04
	BYTE Reserved[0x60 - 0x0C];
} KPROCESS, *PKPROCESS; // 60

typedef struct _KTHREAD
{
	BYTE Reserved1[0x5C];
	PVOID StackBase; // 5C
	PVOID StackLimit; // 60
	PVOID KernelStack; // 64
	PVOID TlsData; // 68
	BYTE Reserved2[0x70 - 0x6C];
	BYTE Priority; // 70
	BYTE Reserved3[0x84 - 0x71];
	PKPROCESS Process; // 84
	BYTE Reserved4[0xBC - 0x88];
	CHAR SuspendCount; // BC
	BYTE Reserved5[0xBF - 0xBD];
	BYTE CurrentProcessor; // BF
	BYTE Reserved6[0x110 - 0xC0];
	LIST_ENTRY ThreadListEntry; // 110
	BYTE Reserved7[0x130 - 0x118];
	LARGE_INTEGER CreateTime; // 130
	BYTE Reserved8[0x14C - 0x138];
	PVOID ThreadId; // 14C
	PVOID StartAddress; // 150
	BYTE Reserved9[0x15C - 0x154];
	PVOID DebugMonitorData; // 15C
	DWORD LastWin32ErrorCode; // 160
	BYTE Reserved10[0x16C - 0x164];
	DWORD CreateOptions; // 16C
	BYTE Reserved11[0xAB0 - 0x170];
} KTHREAD, *PKTHREAD; // AB0

typedef struct _KPRCB
{
	PKTHREAD CurrentThread; // 00
	BYTE Reserved[0x1A8 - 0x04];
} KPRCB, *PKPRCB; // 1A8

// Processor control region, at r13
typedef struct _KPCR
{
	PVOID TlsData; // 00
	BYTE Reserved1[0x18 - 0x04];
	BYTE CurrentIrql; // 18
	BYTE Reserved2[0x70 - 0x19];
	PVOID StackBase; // 70
	PVOID StackLimit; // 74
	BYTE Reserved3[0x2A8 - 0x78];
	PKPRCB Prcb; // 2A8
	BYTE Reserved4[0x2D0 - 0x2AC];
} KPCR, *PKPCR; // 2D0

// The registers that an exception or interrupt saved
typedef struct _KTRAP_FRAME
{
	BYTE StackFrameHeader[0x50];
	ULONGLONG Gpr0, Gpr1, Gpr2, Gpr3, Gpr4, Gpr5, Gpr6, Gpr7;
	ULONGLONG Gpr8, Gpr9, Gpr10, Gpr11, Gpr12, Gpr13, Gpr14, Gpr15;
	ULONGLONG Gpr16, Gpr17, Gpr18, Gpr19, Gpr20, Gpr21, Gpr22, Gpr23;
	ULONGLONG Gpr24, Gpr25, Gpr26, Gpr27, Gpr28, Gpr29, Gpr30, Gpr31; // 50-148
	BYTE Reserved[0x50]; // 150
	ULONGLONG Ctr; // 1A0
	DWORD Lr; // 1A8
	DWORD Iar; // 1AC
	DWORD Cr; // 1B0
	DWORD Msr; // 1B4
	DWORD Xer; // 1B8
	DWORD UserModeControl; // 1BC
} KTRAP_FRAME, *PKTRAP_FRAME; // 1C0

// A loaded module, in PsLoadedModuleList
typedef struct _LDR_DATA_TABLE_ENTRY
{
	LIST_ENTRY InLoadOrderLinks; // 00
	LIST_ENTRY InClosureOrderLinks; // 08
	LIST_ENTRY InInitializationOrderLinks; // 10
	PVOID NtHeadersBase; // 18
	PVOID ImageBase; // 1C
	DWORD SizeOfNtImage; // 20
	UNICODE_STRING FullDllName; // 24
	UNICODE_STRING BaseDllName; // 2C
	DWORD Flags; // 34
	DWORD SizeOfFullImage; // 38
	PVOID EntryPoint; // 3C
	WORD LoadCount; // 40
	WORD ModuleIndex; // 42
	PVOID DllBaseOriginal; // 44
	DWORD CheckSum; // 48
	DWORD ModuleLoadFlags; // 4C
	DWORD TimeDateStamp; // 50
	PVOID LoadedImports; // 54
	PVOID XexHeaderBase; // 58
	BYTE Reserved[0x64 - 0x5C];
} LDR_DATA_TABLE_ENTRY, *PLDR_DATA_TABLE_ENTRY; // 64

// Callbacks for thread creation and for the end of a title
typedef struct _EX_THREAD_REGISTRATION *PEX_THREAD_REGISTRATION;
typedef VOID (*pfnThreadNotificationRoutine)(PEX_THREAD_REGISTRATION ThisRegistration, PKTHREAD Thread, BOOL Creating);
typedef struct _EX_THREAD_REGISTRATION
{
	pfnThreadNotificationRoutine NotificationRoutine;
	DWORD Priority;
	LIST_ENTRY ListEntry;
} EX_THREAD_REGISTRATION;

typedef VOID (*pfnTitleTerminateRoutine)();
typedef struct _EX_TITLE_TERMINATE_REGISTRATION
{
	pfnTitleTerminateRoutine NotificationRoutine;
	DWORD Priority;
	LIST_ENTRY ListEntry;
} EX_TITLE_TERMINATE_REGISTRATION, *PEX_TITLE_TERMINATE_REGISTRATION;

// The kernel's clocks
typedef struct _KTIMESTAMP_BUNDLE
{
	ULONGLONG InterruptTime; // 100 ns units since the start
	ULONGLONG SystemTime; // 100 ns units since 1601
	DWORD TickCount; // milliseconds since the start
} KTIMESTAMP_BUNDLE, *PKTIMESTAMP_BUNDLE;

typedef struct _KERNEL_VERSION
{
	WORD Major;
	WORD Minor;
	WORD Build;
	BYTE ApprovalType;
	BYTE QFE;
} KERNEL_VERSION, *PKERNEL_VERSION;

typedef struct _XBOX_HARDWARE_INFO
{
	DWORD Flags;
	BYTE NumberOfProcessors;
	BYTE PCIBridgeRevisionID;
	BYTE Reserved[6];
	WORD BldrMagic;
	WORD BldrFlags;
} XBOX_HARDWARE_INFO, *PXBOX_HARDWARE_INFO;

// What VdGetCurrentDisplayInformation reports
typedef struct _DISPLAY_INFORMATION
{
	USHORT FrontBufferWidth; // 00
	USHORT FrontBufferHeight; // 02
	CHAR FrontBufferColorFormat; // 04
	CHAR FrontBufferPixelFormat; // 05
	BYTE ScalerParameters[0x40 - 0x06]; // includes padding before it
	USHORT DisplayWindowOverscanLeft; // 40
	USHORT DisplayWindowOverscanTop; // 42
	USHORT DisplayWindowOverscanRight; // 44
	USHORT DisplayWindowOverscanBottom; // 46
	USHORT DisplayWidth; // 48
	USHORT DisplayHeight; // 4A
	FLOAT DisplayRefreshRate; // 4C
	UINT DisplayInterlaced; // 50
	CHAR DisplayColorFormat; // 54
	USHORT ActualDisplayWidth; // 56
} DISPLAY_INFORMATION, *PDISPLAY_INFORMATION; // 58

typedef struct _TRANSLATE_SYMLINK
{
	DWORD reserved;
	PANSI_STRING name;
} TRANSLATE_SYMLINK, *PTRANSLATE_SYMLINK;

// A section of a loaded XEX image
typedef struct _XEX_SECTION_HEADER
{
	DWORD Reserved[2];
	DWORD VirtualAddress;
	DWORD VirtualSize;
} XEX_SECTION_HEADER, *PXEX_SECTION_HEADER;

// Exported variables

extern CONST LPCSTR ExLoadedImageName;
extern PXBOX_HARDWARE_INFO XboxHardwareInfo;
extern PKERNEL_VERSION XboxKrnlBaseVersion;
extern PKERNEL_VERSION XboxKrnlVersion;
extern PKTIMESTAMP_BUNDLE KeTimeStampBundle;

// Exported functions. Their types and their order both shape the built image:
// the linker lays out the import table in the order they are declared here.

PVOID ExAllocatePoolWithTag(SIZE_T NumberOfBytes, ULONG Tag);
PVOID ExAllocatePoolTypeWithTag(SIZE_T NumberOfBytes, ULONG Tag, ULONG Type);
VOID ExFreePool(PVOID P);
DWORD ExCreateThread(PHANDLE pHandle, DWORD dwStackSize, LPDWORD lpThreadId, PVOID apiThreadStartup,
	LPTHREAD_START_ROUTINE lpStartAddress, LPVOID lpParameter, DWORD dwCreationFlagsMod);
BOOL ExTerminateThread(DWORD ReturnCode);
VOID ExRegisterThreadNotification(PEX_THREAD_REGISTRATION pRegistration, BOOL Register);
VOID ExRegisterTitleTerminateNotification(PEX_TITLE_TERMINATE_REGISTRATION pRegistration, BOOL Register);

VOID HalReturnToFirmware(DWORD dwPowerDownMode);
HRESULT HalOpenCloseODDTray(BOOL Open);

VOID KeEnterCriticalRegion();
VOID KeLeaveCriticalRegion();
DWORD KeGetCurrentProcessType();
VOID KeInitializeEvent(PKEVENT Event, DWORD Type, BOOL State);
BOOL KeSetEvent(HANDLE Event, DWORD Increment, BOOL Wait);
VOID KeResetEvent(HANDLE Event);
NTSTATUS KeWaitForSingleObject(PVOID Object, DWORD WaitReason, DWORD WaitMode, BOOL Alertable, PLARGE_INTEGER Timeout);
ULONG_PTR KeIpiGenericCall(PVOID BroadcastFunction, ULONG_PTR Context);
VOID KeQuerySystemTime(PULARGE_INTEGER Time);
DWORD KeSuspendThread(HANDLE hThread);
DWORD KeResumeThread(HANDLE hThread);
VOID KeSetBasePriorityThread(PKTHREAD Thread, DWORD Priority);
VOID KeSetSpecialPurposeRegister(DWORD dwRegister, ULONGLONG ulValue);
VOID KeSweepIcacheRange(PVOID Address, DWORD cbBytes);
BYTE KfAcquireSpinLock(PVOID SpinLock);
VOID KfReleaseSpinLock(PVOID SpinLock, BYTE OldIrql);
VOID KeAcquireSpinLockAtRaisedIrql(PVOID SpinLock);
VOID KeReleaseSpinLockFromRaisedIrql(PVOID SpinLock);
BYTE KfRaiseIrql(BYTE NewIrql);
VOID KfLowerIrql(BYTE NewIrql);

NTSTATUS NtClose(HANDLE Handle);
NTSTATUS NtCreateFile(PHANDLE FileHandle, ACCESS_MASK DesiredAccess, POBJECT_ATTRIBUTES ObjectAttributes,
	PIO_STATUS_BLOCK IoStatusBlock, PLARGE_INTEGER AllocationSize, ULONG FileAttributes, ULONG ShareAccess,
	ULONG CreateDisposition, ULONG CreateOptions);
NTSTATUS NtReadFile(HANDLE FileHandle, HANDLE Event, PIO_APC_ROUTINE ApcRoutine, PVOID ApcContext,
	PIO_STATUS_BLOCK IoStatusBlock, PVOID Buffer, ULONG Length, PLARGE_INTEGER ByteOffset);
NTSTATUS NtWriteFile(HANDLE FileHandle, HANDLE Event, PIO_APC_ROUTINE ApcRoutine, PVOID ApcContext,
	PIO_STATUS_BLOCK IoStatusBlock, PVOID Buffer, ULONG Length, PLARGE_INTEGER ByteOffset);
NTSTATUS NtOpenDirectoryObject(PHANDLE DirectoryHandle, POBJECT_ATTRIBUTES ObjectAttributes);
NTSTATUS NtQueryDirectoryObject(HANDLE DirectoryHandle, PVOID Buffer, ULONG Length, BOOLEAN ReturnSingleEntry,
	PULONG Context, PULONG ReturnLength);
NTSTATUS NtOpenSymbolicLinkObject(PHANDLE LinkHandle, POBJECT_ATTRIBUTES ObjectAttributes);
NTSTATUS NtQuerySymbolicLinkObject(HANDLE LinkHandle, PANSI_STRING LinkTarget, PULONG ReturnedLength);
NTSTATUS NtSetSystemTime(PULARGE_INTEGER SystemTime, PULARGE_INTEGER PreviousTime);
NTSTATUS NtQueryDirectoryFile(HANDLE FileHandle, HANDLE Event, PIO_APC_ROUTINE ApcRoutine, PVOID ApcContext,
	PIO_STATUS_BLOCK IoStatusBlock, PVOID FileInformation, ULONG Length, PANSI_STRING FileMask, PVOID Reserved);
NTSTATUS NtQueryVolumeInformationFile(HANDLE FileHandle, PIO_STATUS_BLOCK IoStatusBlock, PVOID FileSystemInformation,
	ULONG Length, FS_INFORMATION_CLASS FileSystemInformationClass);
NTSTATUS NtQueryInformationFile(HANDLE FileHandle, PIO_STATUS_BLOCK IoStatusBlock, PVOID FileInformation,
	ULONG Length, FILE_INFORMATION_CLASS FileInformationClass);
NTSTATUS NtSetInformationFile(HANDLE FileHandle, PIO_STATUS_BLOCK IoStatusBlock, PVOID FileInformation,
	ULONG Length, DWORD FileInformationClass);
NTSTATUS NtQueryFullAttributesFile(POBJECT_ATTRIBUTES ObjectAttributes, PFILE_NETWORK_OPEN_INFORMATION Attributes);

PVOID MmCreateKernelStack(DWORD Size, DWORD Type);
PVOID MmDbgReadCheck(PVOID pAddress);
PVOID MmDbgWriteCheck(PVOID pAddress, PHANDLE pHandle);
VOID MmDbgReleaseAddress(PVOID pAddress, PHANDLE pHandle);
DWORD MmGetPhysicalAddress(PVOID Address);
BOOL MmIsAddressValid(PVOID Address);

NTSTATUS ObCreateSymbolicLink(PANSI_STRING LinkName, PANSI_STRING DeviceName);
NTSTATUS ObTranslateSymbolicLink(PVOID Object, PANSI_STRING LinkTarget);
HRESULT ObLookupAnyThreadByThreadId(DWORD dwThreadId, PKTHREAD *pthr);
VOID ObDereferenceObject(PVOID Object);

VOID RtlInitAnsiString(PANSI_STRING DestinationString, const char *SourceString);
HRESULT RtlNtStatusToDosError(NTSTATUS Status);
PIMAGE_NT_HEADERS RtlImageNtHeader(PVOID ModuleAddress);
PVOID RtlImageDirectoryEntryToData(PVOID BaseAddress, BOOL MappedAsImage, USHORT Directory, PULONG Size);
PVOID RtlImageXexHeaderField(PVOID XexHeaderBase, DWORD Key);

ULONG __cdecl DbgPrint(PCH Format, ...);
int __cdecl RtlSprintf(CHAR *Buffer, const CHAR *Format, ...);
int __cdecl RtlSnprintf(CHAR *Buffer, int SizeInBytes, const CHAR *Format, ...);
int __cdecl RtlVsnprintf(CHAR *Buffer, int SizeInBytes, const CHAR *Format, va_list va);

VOID VdDisplayFatalError(DWORD Error);
VOID VdGetCurrentDisplayInformation(PDISPLAY_INFORMATION DisplayInfo);
NTSTATUS XeKeysGetConsoleID(PVOID KeyBuffer, char *KeyString);
NTSTATUS XexGetModuleHandle(LPCSTR XexName, HMODULE *ModuleHandle);
NTSTATUS XexGetProcedureAddress(HMODULE ModuleHandle, DWORD dwOrdinal, PVOID OutAddress);

#ifdef __cplusplus
}
#endif

#endif
