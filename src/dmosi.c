#include <errno.h>
#include <string.h>
#include "dmod.h"
#include "dmosi.h"

// Default values for spawned processes
#define DMOSI_DEFAULT_STACK_SIZE 1024
#define DMOSI_DEFAULT_PRIORITY 0

/**
 * @brief Default (weak) implementation of dmosi_init
 *
 * Overridden by the platform-specific dmosi backend (e.g. dmosi-freertos,
 * dmosi-posix). This default is used when no backend has been linked in.
 *
 * @return bool Always false
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, bool, _init,   (void) )
{
    return false;
}

/**
 * @brief Default (weak) implementation of dmosi_deinit
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @return bool Always false
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, bool, _deinit, (void) )
{
    return false;
}

/**
 * @brief Default (weak) implementation of dmosi_is_started
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @return bool Always false
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, bool, _is_started, (void) )
{
    return false;
}

//==============================================================================
//                              MUTEX API
//==============================================================================
/**
 * @brief Default (weak) implementation of dmosi_mutex_create
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param recursive Whether the mutex should be recursive (unused)
 * @return dmosi_mutex_t Always NULL
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, dmosi_mutex_t, _mutex_create,    (bool recursive) )
{
    return NULL;
}

/**
 * @brief Default (weak) implementation of dmosi_mutex_destroy
 *
 * Overridden by the platform-specific dmosi backend. This default is a no-op,
 * used when no backend has been linked in.
 *
 * @param mutex Mutex handle to destroy (unused)
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, void, _mutex_destroy,   (dmosi_mutex_t mutex) )
{
    (void)mutex;
}

/**
 * @brief Default (weak) implementation of dmosi_mutex_lock
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param mutex Mutex handle to lock (unused)
 * @return int Always -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _mutex_lock,      (dmosi_mutex_t mutex) )
{
    (void)mutex;
    return -ENOSYS;
}

/**
 * @brief Default (weak) implementation of dmosi_mutex_unlock
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param mutex Mutex handle to unlock (unused)
 * @return int Always -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _mutex_unlock,    (dmosi_mutex_t mutex) )
{
    (void)mutex;
    return -ENOSYS;
}

//==============================================================================
//                              Semaphore API
//==============================================================================
/**
 * @brief Default (weak) implementation of dmosi_semaphore_create
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param initial_count Initial count for the semaphore (unused)
 * @param max_count Maximum count for the semaphore (unused)
 * @return dmosi_semaphore_t Always NULL
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, dmosi_semaphore_t, _semaphore_create,  (uint32_t initial_count, uint32_t max_count) )
{
    (void)initial_count;
    (void)max_count;
    return NULL;
}

/**
 * @brief Default (weak) implementation of dmosi_semaphore_destroy
 *
 * Overridden by the platform-specific dmosi backend. This default is a no-op,
 * used when no backend has been linked in.
 *
 * @param semaphore Semaphore handle to destroy (unused)
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, void, _semaphore_destroy, (dmosi_semaphore_t semaphore) )
{
    (void)semaphore;
}

/**
 * @brief Default (weak) implementation of dmosi_semaphore_wait
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param semaphore Semaphore handle (unused)
 * @param count Number of semaphore units to take (unused)
 * @param timeout_ms Timeout in milliseconds (unused)
 * @return int Always -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 2.0, int, _semaphore_wait,    (dmosi_semaphore_t semaphore, uint32_t count, int32_t timeout_ms) )
{
    (void)semaphore;
    (void)count;
    (void)timeout_ms;
    return -ENOSYS;
}

/**
 * @brief Default (weak) implementation of dmosi_semaphore_post
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param semaphore Semaphore handle (unused)
 * @param count Number of semaphore units to release (unused)
 * @return int Always -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 2.0, int, _semaphore_post,    (dmosi_semaphore_t semaphore, uint32_t count) )
{
    (void)semaphore;
    (void)count;
    return -ENOSYS;
}

//==============================================================================
//                              Thread API
//==============================================================================
/**
 * @brief Default (weak) implementation of dmosi_thread_create
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param entry Entry function for the thread (unused)
 * @param arg Argument to pass to the entry function (unused)
 * @param priority Thread priority (unused)
 * @param stack_size Stack size for the thread (unused)
 * @param name Name of the thread (unused)
 * @param process Process to associate the thread with (unused)
 * @return dmosi_thread_t Always NULL
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, dmosi_thread_t, _thread_create,    (dmosi_thread_entry_t entry, void* arg, int priority, size_t stack_size, const char* name, dmosi_process_t process) )
{
    (void)entry;
    (void)arg;
    (void)priority;
    (void)stack_size;
    (void)name;
    (void)process;
    return NULL;
}

/**
 * @brief Default (weak) implementation of dmosi_thread_destroy
 *
 * Overridden by the platform-specific dmosi backend. This default is a no-op,
 * used when no backend has been linked in.
 *
 * @param thread Thread handle to destroy (unused)
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, void, _thread_destroy,   (dmosi_thread_t thread) )
{
    (void)thread;
}

/**
 * @brief Default (weak) implementation of dmosi_thread_join
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param thread Thread handle to join (unused)
 * @return int Always -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _thread_join,      (dmosi_thread_t thread) )
{
    (void)thread;
    return -ENOSYS;
}

/**
 * @brief Default (weak) implementation of dmosi_thread_kill
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param thread Thread handle to kill (unused)
 * @param status Exit status code (unused)
 * @return int Always -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _thread_kill,      (dmosi_thread_t thread, int status) )
{
    (void)thread;
    (void)status;
    return -ENOSYS;
}

/**
 * @brief Default (weak) implementation of dmosi_thread_current
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @return dmosi_thread_t Always NULL
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, dmosi_thread_t, _thread_current,   (void) )
{
    return NULL;
}

/**
 * @brief Default (weak) implementation of dmosi_thread_sleep
 *
 * Overridden by the platform-specific dmosi backend. This default is a no-op,
 * used when no backend has been linked in.
 *
 * @param ms Time to sleep in milliseconds (unused)
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, void, _thread_sleep,     (uint32_t ms) )
{
    (void)ms;
}

/**
 * @brief Default (weak) implementation of dmosi_thread_get_name
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param thread Thread handle (unused)
 * @return const char* Always NULL
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, const char*, _thread_get_name,  (dmosi_thread_t thread) )
{
    (void)thread;
    return NULL;
}

/**
 * @brief Default (weak) implementation of dmosi_thread_get_module_name
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param thread Thread handle (unused)
 * @return const char* Always NULL
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, const char*, _thread_get_module_name,  (dmosi_thread_t thread) )
{
    (void)thread;
    return NULL;
}

/**
 * @brief Default (weak) implementation of dmosi_thread_get_errno_ptr
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in: without threads there is no per-thread
 * errno either, so every caller - by definition then not a thread of the
 * system - shares the one cell the API documents for such callers, and the
 * pointer is never NULL.
 *
 * @param thread Thread handle (unused)
 * @return int* Pointer to the one shared error number cell, never NULL
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int*, _thread_get_errno_ptr,    (dmosi_thread_t thread) )
{
    (void)thread;
    static int shared_errno = 0;
    return &shared_errno;
}

/**
 * @brief Default (weak) implementation of dmosi_thread_get_priority
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param thread Thread handle (unused)
 * @return int Always 0
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _thread_get_priority,  (dmosi_thread_t thread) )
{
    (void)thread;
    return 0;
}

/**
 * @brief Default (weak) implementation of dmosi_thread_get_process
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param thread Thread handle (unused)
 * @return dmosi_process_t Always NULL
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, dmosi_process_t, _thread_get_process, (dmosi_thread_t thread) )
{
    (void)thread;
    return NULL;
}

/**
 * @brief Default (weak) implementation of dmosi_thread_get_all
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param threads Pointer to array to fill with thread handles (unused)
 * @param max_count Maximum number of handles to write (unused)
 * @return size_t Always 0
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, size_t, _thread_get_all, (dmosi_thread_t* threads, size_t max_count) )
{
    (void)threads;
    (void)max_count;
    return 0;
}

/**
 * @brief Default (weak) implementation of dmosi_thread_get_by_process
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process handle whose threads to retrieve (unused)
 * @param threads Pointer to array to fill with thread handles (unused)
 * @param max_count Maximum number of handles to write (unused)
 * @return size_t Always 0
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, size_t, _thread_get_by_process, (dmosi_process_t process, dmosi_thread_t* threads, size_t max_count) )
{
    (void)process;
    (void)threads;
    (void)max_count;
    return 0;
}

/**
 * @brief Default (weak) implementation of dmosi_thread_get_info
 *
 * Overridden by the platform-specific dmosi backend. This default fills @p info
 * with zeroed/terminated values and reports failure, used when no backend has
 * been linked in.
 *
 * @param thread Thread handle (unused)
 * @param info Pointer to a dmosi_thread_info_t structure to fill
 * @return int -EINVAL if @p info is NULL, otherwise -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _thread_get_info, (dmosi_thread_t thread, dmosi_thread_info_t* info) )
{
    (void)thread;
    if (info == NULL) {
        return -EINVAL;
    }
    info->stack_total   = 0;
    info->stack_current = 0;
    info->stack_peak    = 0;
    info->state         = DMOSI_THREAD_STATE_TERMINATED;
    info->cpu_usage     = 0.0f;
    info->runtime_ms    = 0;
    return -ENOSYS;
}

/**
 * @brief Default (weak) implementation of dmosi_thread_register_exit_callback
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param thread Thread handle to observe (unused)
 * @param callback Callback function to invoke on thread exit (unused)
 * @param arg User-provided argument passed to the callback (unused)
 * @return dmosi_thread_exit_callback_handle_t Always NULL
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, dmosi_thread_exit_callback_handle_t, _thread_register_exit_callback,   (dmosi_thread_t thread, dmosi_thread_exit_callback_t callback, void* arg) )
{
    (void)thread;
    (void)callback;
    (void)arg;
    return NULL;
}

/**
 * @brief Default (weak) implementation of dmosi_thread_unregister_exit_callback
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param thread Thread handle the callback was registered on (unused)
 * @param handle Handle returned by dmosi_thread_register_exit_callback (unused)
 * @return int Always -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _thread_unregister_exit_callback, (dmosi_thread_t thread, dmosi_thread_exit_callback_handle_t handle) )
{
    (void)thread;
    (void)handle;
    return -ENOSYS;
}

//==============================================================================
//                              Process API
//==============================================================================
/**
 * @brief Default (weak) implementation of dmosi_process_create
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param name Name of the process (unused)
 * @param module_name Module name to associate with the process (unused)
 * @param parent Parent process (unused)
 * @return dmosi_process_t Always NULL
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, dmosi_process_t, _process_create,    (const char* name, const char* module_name, dmosi_process_t parent) )
{
    (void)name;
    (void)module_name;
    (void)parent;
    return NULL;
}

/**
 * @brief Default (weak) implementation of dmosi_process_destroy
 *
 * Overridden by the platform-specific dmosi backend. This default is a no-op,
 * used when no backend has been linked in.
 *
 * @param process Process handle to destroy (unused)
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, void, _process_destroy,   (dmosi_process_t process) )
{
    (void)process;
}

/**
 * @brief Default (weak) implementation of dmosi_process_kill
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process handle to kill (unused)
 * @param status Exit status code (unused)
 * @return int Always -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _process_kill,      (dmosi_process_t process, int status) )
{
    (void)process;
    (void)status;
    return -ENOSYS;
}

/**
 * @brief Default (weak) implementation of dmosi_process_wait
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process handle to wait for (unused)
 * @param timeout_ms Timeout in milliseconds (unused)
 * @return int Always -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _process_wait,      (dmosi_process_t process, int32_t timeout_ms) )
{
    (void)process;
    (void)timeout_ms;
    return -ENOSYS;
}

/**
 * @brief Default (weak) implementation of dmosi_process_current
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @return dmosi_process_t Always NULL
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, dmosi_process_t, _process_current,   (void) )
{
    return NULL;
}

/**
 * @brief Default (weak) implementation of dmosi_process_set_current
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process handle to set as current (unused)
 * @return int Always -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _process_set_current, (dmosi_process_t process) )
{
    (void)process;
    return -ENOSYS;
}

/**
 * @brief Default (weak) implementation of dmosi_process_get_state
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process handle (unused)
 * @return dmosi_process_state_t Always DMOSI_PROCESS_STATE_TERMINATED
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, dmosi_process_state_t, _process_get_state, (dmosi_process_t process) )
{
    (void)process;
    return DMOSI_PROCESS_STATE_TERMINATED;
}

/**
 * @brief Default (weak) implementation of dmosi_process_get_id
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process handle (unused)
 * @return dmosi_process_id_t Always 0
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, dmosi_process_id_t, _process_get_id, (dmosi_process_t process) )
{
    (void)process;
    return 0;
}

/**
 * @brief Default (weak) implementation of dmosi_process_set_id
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process handle (unused)
 * @param pid Process ID to set (unused)
 * @return int Always -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _process_set_id,    (dmosi_process_t process, dmosi_process_id_t pid) )
{
    (void)process;
    (void)pid;
    return -ENOSYS;
}

/**
 * @brief Default (weak) implementation of dmosi_process_get_name
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process handle (unused)
 * @return const char* Always NULL
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, const char*, _process_get_name,  (dmosi_process_t process) )
{
    (void)process;
    return NULL;
}

/**
 * @brief Default (weak) implementation of dmosi_process_get_module_name
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process handle (unused)
 * @return const char* Always NULL
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, const char*, _process_get_module_name, (dmosi_process_t process) )
{
    (void)process;
    return NULL;
}

/**
 * @brief Default (weak) implementation of dmosi_process_set_module_name
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process handle (unused)
 * @param module_name Module name to associate with the process (unused)
 * @return int Always -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _process_set_module_name, (dmosi_process_t process, const char* module_name) )
{
    (void)process;
    (void)module_name;
    return -ENOSYS;
}

/**
 * @brief Default (weak) implementation of dmosi_process_set_context
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process handle (unused)
 * @param context Dmod_Context_t the process is running (unused)
 * @return int Always -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _process_set_context, (dmosi_process_t process, Dmod_Context_t* context) )
{
    (void)process;
    (void)context;
    return -ENOSYS;
}

/**
 * @brief Default (weak) implementation of dmosi_process_get_context
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process handle (unused)
 * @return Dmod_Context_t* Always NULL
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, Dmod_Context_t*, _process_get_context, (dmosi_process_t process) )
{
    (void)process;
    return NULL;
}

/**
 * @brief Default (weak) implementation of dmosi_process_set_foreground_module
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process handle (unused)
 * @param context Context to mark as the foreground module (unused)
 * @return int Always -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _process_set_foreground_module, (dmosi_process_t process, Dmod_Context_t* context) )
{
    (void)process;
    (void)context;
    return -ENOSYS;
}

/**
 * @brief Default (weak) implementation of dmosi_process_get_foreground_module
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process handle (unused)
 * @return Dmod_Context_t* Always NULL
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, Dmod_Context_t*, _process_get_foreground_module, (dmosi_process_t process) )
{
    (void)process;
    return NULL;
}

/**
 * @brief Default (weak) implementation of dmosi_process_set_uid
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process handle (unused)
 * @param uid User ID to set (unused)
 * @return int Always -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _process_set_uid,   (dmosi_process_t process, dmosi_user_id_t uid) )
{
    (void)process;
    (void)uid;
    return -ENOSYS;
}

/**
 * @brief Default (weak) implementation of dmosi_process_get_uid
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process handle (unused)
 * @return dmosi_user_id_t Always 0
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, dmosi_user_id_t, _process_get_uid,   (dmosi_process_t process) )
{
    (void)process;
    return 0;
}

/**
 * @brief Default (weak) implementation of dmosi_process_set_pwd
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process handle (unused)
 * @param pwd Working directory path (unused)
 * @return int Always -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _process_set_pwd,   (dmosi_process_t process, const char* pwd) )
{
    (void)process;
    (void)pwd;
    return -ENOSYS;
}

/**
 * @brief Default (weak) implementation of dmosi_process_get_pwd
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process handle (unused)
 * @return const char* Always NULL
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, const char*, _process_get_pwd,   (dmosi_process_t process) )
{
    (void)process;
    return NULL;
}

/**
 * @brief Default (weak) implementation of dmosi_process_set_command
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process handle (unused)
 * @param command Command line string to associate with the process (unused)
 * @return int Always -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _process_set_command, (dmosi_process_t process, const char* command) )
{
    (void)process;
    (void)command;
    return -ENOSYS;
}

/**
 * @brief Default (weak) implementation of dmosi_process_set_command_args
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process handle (unused)
 * @param argc Number of arguments in argv (unused)
 * @param argv Argument array (unused)
 * @return int Always -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _process_set_command_args, (dmosi_process_t process, int argc, char* argv[]) )
{
    (void)process;
    (void)argc;
    (void)argv;
    return -ENOSYS;
}

/**
 * @brief Default (weak) implementation of dmosi_process_get_command
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process handle (unused)
 * @return const char* Always NULL
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, const char*, _process_get_command, (dmosi_process_t process) )
{
    (void)process;
    return NULL;
}

/**
 * @brief Default (weak) implementation of dmosi_process_set_stream
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process handle (unused)
 * @param index Stream slot to set (unused)
 * @param path Path to bind to the stream slot (unused)
 * @return int Always -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _process_set_stream,   (dmosi_process_t process, dmosi_stream_index_t index, const char* path) )
{
    (void)process;
    (void)index;
    (void)path;
    return -ENOSYS;
}

/**
 * @brief Default (weak) implementation of dmosi_process_get_stream
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process handle (unused)
 * @param index Stream slot to query (unused)
 * @return void* Always NULL
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, void*, _process_get_stream,   (dmosi_process_t process, dmosi_stream_index_t index) )
{
    (void)process;
    (void)index;
    return NULL;
}

/**
 * @brief Default (weak) implementation of dmosi_process_get_stream_path
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process handle (unused)
 * @param index Stream slot to query (unused)
 * @return const char* Always NULL
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, const char*, _process_get_stream_path, (dmosi_process_t process, dmosi_stream_index_t index) )
{
    (void)process;
    (void)index;
    return NULL;
}

/**
 * @brief Default (weak) implementation of dmosi_process_lock_stream
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process handle (unused)
 * @param index Stream slot to lock (unused)
 * @return int Always -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _process_lock_stream,  (dmosi_process_t process, dmosi_stream_index_t index) )
{
    (void)process;
    (void)index;
    return -ENOSYS;
}

/**
 * @brief Default (weak) implementation of dmosi_process_unlock_stream
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process handle (unused)
 * @param index Stream slot to unlock (unused)
 * @return int Always -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _process_unlock_stream, (dmosi_process_t process, dmosi_stream_index_t index) )
{
    (void)process;
    (void)index;
    return -ENOSYS;
}

/**
 * @brief Default (weak) implementation of dmosi_process_find_by_name
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param name Process name to search for (unused)
 * @return dmosi_process_t Always NULL
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, dmosi_process_t, _process_find_by_name, (const char* name) )
{
    (void)name;
    return NULL;
}

/**
 * @brief Default (weak) implementation of dmosi_process_find_by_id
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param pid Process ID to search for (unused)
 * @return dmosi_process_t Always NULL
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, dmosi_process_t, _process_find_by_id,   (dmosi_process_id_t pid) )
{
    (void)pid;
    return NULL;
}

/**
 * @brief Default (weak) implementation of dmosi_process_get_exit_status
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process handle (unused)
 * @return int Always 0
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _process_get_exit_status, (dmosi_process_t process) )
{
    (void)process;
    return 0;
}

/**
 * @brief Default (weak) implementation of dmosi_process_set_exit_status
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process handle (unused)
 * @param exit_status Exit status to set (unused)
 * @return int Always -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _process_set_exit_status, (dmosi_process_t process, int exit_status) )
{
    (void)process;
    (void)exit_status;
    return -ENOSYS;
}

/**
 * @brief Default (weak) implementation of dmosi_process_get_parent
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process handle (unused)
 * @return dmosi_process_t Always NULL
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, dmosi_process_t, _process_get_parent, (dmosi_process_t process) )
{
    (void)process;
    return NULL;
}

/**
 * @brief Default (weak) implementation of dmosi_process_register_exit_callback
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process handle to observe (unused)
 * @param callback Callback function to invoke on process exit (unused)
 * @param arg User-provided argument passed to the callback (unused)
 * @return dmosi_process_exit_callback_handle_t Always NULL
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, dmosi_process_exit_callback_handle_t, _process_register_exit_callback,   (dmosi_process_t process, dmosi_process_exit_callback_t callback, void* arg) )
{
    (void)process;
    (void)callback;
    (void)arg;
    return NULL;
}

/**
 * @brief Default (weak) implementation of dmosi_process_unregister_exit_callback
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process handle the callback was registered on (unused)
 * @param handle Handle returned by dmosi_process_register_exit_callback (unused)
 * @return int Always -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _process_unregister_exit_callback, (dmosi_process_t process, dmosi_process_exit_callback_handle_t handle) )
{
    (void)process;
    (void)handle;
    return -ENOSYS;
}

//==============================================================================
//                              Signal API
//==============================================================================
/**
 * @brief Default (weak) implementation of dmosi_process_signal
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process handle to signal (unused)
 * @param signal Signal to deliver (unused)
 * @return int Always -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _process_signal, (dmosi_process_t process, dmosi_signal_t signal) )
{
    (void)process;
    (void)signal;
    return -ENOSYS;
}

/**
 * @brief Default (weak) implementation of dmosi_process_set_signal_disposition
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process handle (unused)
 * @param signal Signal whose disposition to set (unused)
 * @param disposition New disposition (unused)
 * @return int Always -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _process_set_signal_disposition, (dmosi_process_t process, dmosi_signal_t signal, dmosi_signal_disposition_t disposition) )
{
    (void)process;
    (void)signal;
    (void)disposition;
    return -ENOSYS;
}

/**
 * @brief Default (weak) implementation of dmosi_process_take_signal
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in - reported as "no signal pending", the
 * same state a polling caller would see on a system that never delivers
 * anything.
 *
 * @param process Process handle (unused)
 * @param signal Output (unused)
 * @return int Always -EAGAIN
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _process_take_signal, (dmosi_process_t process, dmosi_signal_t* signal) )
{
    (void)process;
    (void)signal;
    return -EAGAIN;
}

//==============================================================================
//                              Queue API
//==============================================================================
/**
 * @brief Default (weak) implementation of dmosi_queue_create
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param item_size Size of each item in the queue (unused)
 * @param queue_length Maximum number of items in the queue (unused)
 * @return dmosi_queue_t Always NULL
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, dmosi_queue_t, _queue_create,  (size_t item_size, uint32_t queue_length) )
{
    (void)item_size;
    (void)queue_length;
    return NULL;
}

/**
 * @brief Default (weak) implementation of dmosi_queue_destroy
 *
 * Overridden by the platform-specific dmosi backend. This default is a no-op,
 * used when no backend has been linked in.
 *
 * @param queue Queue handle to destroy (unused)
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, void, _queue_destroy, (dmosi_queue_t queue) )
{
    (void)queue;
}

/**
 * @brief Default (weak) implementation of dmosi_queue_send
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param queue Queue handle (unused)
 * @param item Pointer to the item to send (unused)
 * @param timeout_ms Timeout in milliseconds (unused)
 * @return int Always -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _queue_send,    (dmosi_queue_t queue, const void* item, int32_t timeout_ms) )
{
    (void)queue;
    (void)item;
    (void)timeout_ms;
    return -ENOSYS;
}

/**
 * @brief Default (weak) implementation of dmosi_queue_receive
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param queue Queue handle (unused)
 * @param item Pointer to buffer to receive the item (unused)
 * @param timeout_ms Timeout in milliseconds (unused)
 * @return int Always -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _queue_receive, (dmosi_queue_t queue, void* item, int32_t timeout_ms) )
{
    (void)queue;
    (void)item;
    (void)timeout_ms;
    return -ENOSYS;
}

//==============================================================================
//                              Timer API
//==============================================================================
/**
 * @brief Default (weak) implementation of dmosi_timer_create
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param callback Callback function to execute when timer expires (unused)
 * @param arg Argument to pass to the callback function (unused)
 * @param period_ms Timer period in milliseconds (unused)
 * @param auto_reload Whether the timer should auto-reload (unused)
 * @return dmosi_timer_t Always NULL
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, dmosi_timer_t, _timer_create,  (dmosi_timer_callback_t callback, void* arg, uint32_t period_ms, bool auto_reload) )
{
    (void)callback;
    (void)arg;
    (void)period_ms;
    (void)auto_reload;
    return NULL;
}

/**
 * @brief Default (weak) implementation of dmosi_timer_destroy
 *
 * Overridden by the platform-specific dmosi backend. This default is a no-op,
 * used when no backend has been linked in.
 *
 * @param timer Timer handle to destroy (unused)
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, void, _timer_destroy, (dmosi_timer_t timer) )
{
    (void)timer;
}

/**
 * @brief Default (weak) implementation of dmosi_timer_start
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param timer Timer handle to start (unused)
 * @return int Always -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _timer_start,   (dmosi_timer_t timer) )
{
    (void)timer;
    return -ENOSYS;
}

/**
 * @brief Default (weak) implementation of dmosi_timer_stop
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param timer Timer handle to stop (unused)
 * @return int Always -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _timer_stop,    (dmosi_timer_t timer) )
{
    (void)timer;
    return -ENOSYS;
}

/**
 * @brief Default (weak) implementation of dmosi_timer_reset
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param timer Timer handle to reset (unused)
 * @return int Always -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _timer_reset,   (dmosi_timer_t timer) )
{
    (void)timer;
    return -ENOSYS;
}

/**
 * @brief Default (weak) implementation of dmosi_timer_set_period
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param timer Timer handle (unused)
 * @param period_ms New timer period in milliseconds (unused)
 * @return int Always -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _timer_set_period, (dmosi_timer_t timer, uint32_t period_ms) )
{
    (void)timer;
    (void)period_ms;
    return -ENOSYS;
}

/**
 * @brief Default (weak) implementation of dmosi_timer_get_period
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param timer Timer handle (unused)
 * @return uint32_t Always 0
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, uint32_t, _timer_get_period, (dmosi_timer_t timer) )
{
    (void)timer;
    return 0;
}

//==============================================================================
//                              Interrupt Handler API
//==============================================================================
/**
 * @brief Default (weak) implementation of dmosi_context_switch_handler
 *
 * Overridden by the RTOS-specific context-switch routine. This default is a
 * no-op, used when no backend has been linked in.
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, void, _context_switch_handler, (void) )
{
}

/**
 * @brief Default (weak) implementation of dmosi_syscall_handler
 *
 * Overridden by the RTOS-specific system-call entry routine. This default is
 * a no-op, used when no backend has been linked in.
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, void, _syscall_handler,         (void) )
{
}

/**
 * @brief Default (weak) implementation of dmosi_tick_handler
 *
 * Overridden by the RTOS-specific tick routine. This default is a no-op,
 * used when no backend has been linked in.
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, void, _tick_handler,            (void) )
{
}

/**
 * @brief Default (weak) implementation of dmosi_get_min_interrupt_priority
 *
 * Overridden by the platform-specific dmosi backend. This default reports
 * that any interrupt priority is safe to use, used when no backend has been
 * linked in.
 *
 * @return uint32_t Always 0
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, uint32_t, _get_min_interrupt_priority, (void) )
{
    return 0;
}

//==============================================================================
//                              Fault API - Default (weak) Implementations
//==============================================================================

/**
 * @brief Default (weak) implementation of dmosi_thread_fault
 *
 * Overridden by the platform-specific dmosi backend. Without a backend
 * there are no threads a fault could be contained to, so every fault is
 * fatal to the system.
 *
 * @param fault Description of the fault (unused)
 * @param recovery Where the thread would continue (unused)
 * @return bool Always false
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, bool, _thread_fault, (const dmosi_fault_t* fault, dmosi_fault_recovery_t* recovery) )
{
    (void)fault;
    (void)recovery;
    return false;
}

/**
 * @brief Default (weak) implementation of dmosi_thread_fault_supervisor_restart
 *
 * Overridden by a thread backend that has a thread for handling faults.
 *
 * @return int Always -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _thread_fault_supervisor_restart, (void) )
{
    return -ENOSYS;
}

/**
 * @brief Default (weak) implementation of dmosi_stack_guard_select
 *
 * Overridden by an architecture that can protect memory. Without it a stack
 * overflow is found by the thread backend's own check.
 *
 * @param stack_base Lowest address of the stack (unused)
 * @param stack_size Size of the stack in bytes (unused)
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, void, _stack_guard_select, (const void* stack_base, size_t stack_size) )
{
    (void)stack_base;
    (void)stack_size;
}

/**
 * @brief Default (weak) implementation of dmosi_process_fault
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @param process Process to terminate (unused)
 * @param fault Description of the fault (unused)
 * @return int Always -ENOSYS
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, int, _process_fault, (dmosi_process_t process, const dmosi_fault_t* fault) )
{
    (void)process;
    (void)fault;
    return -ENOSYS;
}

//==============================================================================
//                              System Time API
//==============================================================================
/**
 * @brief Default (weak) implementation of dmosi_get_tick_count
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @return uint32_t Always 0
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, uint32_t, _get_tick_count, (void) )
{
    return 0;
}

//==============================================================================
//                              Random Number API
//==============================================================================
/**
 * @brief Default (weak) implementation of dmosi_rand32
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 *
 * @return uint32_t Always 0
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, uint32_t, _rand32, (void) )
{
    return 0;
}

/**
 * @brief Default (weak) implementation of dmosi_rand_bytes
 *
 * Overridden by the platform-specific dmosi backend. This default is used
 * when no backend has been linked in.
 */
DMOD_INPUT_WEAK_API_DECLARATION( dmosi, 1.0, void, _rand_bytes, (uint8_t* buffer, size_t len) )
{
    if (buffer != NULL) memset(buffer, 0, len);
}

//==============================================================================
//                              DMOD Mutex API Implementation
//==============================================================================
#if !defined(DMOSI_DONT_IMPLEMENT_DMOD_API) && !defined(DMOSI_DONT_IMPLEMENT_DMOD_API_MUTEX)

/**
 * @brief DMOD mutex implementation using DMOSI
 *
 * This implementation provides the DMOD mutex API using the underlying
 * DMOSI mutex operations. It is only compiled when DMOSI_DONT_IMPLEMENT_DMOD_API
 * and DMOSI_DONT_IMPLEMENT_DMOD_API_MUTEX are not defined.
 *
 * @note These functions assume dmosi_mutex_t is pointer-compatible with void*.
 *       The opaque dmosi_mutex_t type is defined as 'struct dmosi_mutex*', which
 *       is safely castable to/from void*.
 */

/**
 * @brief DMOD Mutex_New implementation using DMOSI
 *
 * @param recursive Whether the mutex should be recursive
 * @return void* Created mutex handle (as a dmosi_mutex_t), NULL on failure
 */
void* Dmod_Mutex_New(bool recursive)
{
    return (void*)dmosi_mutex_create(recursive);
}

/**
 * @brief DMOD Mutex_Delete implementation using DMOSI
 *
 * @param mutex Mutex handle (as a dmosi_mutex_t) to destroy
 */
void Dmod_Mutex_Delete(void* mutex)
{
    dmosi_mutex_destroy((dmosi_mutex_t)mutex);
}

/**
 * @brief DMOD Mutex_Lock implementation using DMOSI
 *
 * @param mutex Mutex handle (as a dmosi_mutex_t) to lock
 * @return int 0 on success, negative error code on failure
 */
int Dmod_Mutex_Lock(void* mutex)
{
    return dmosi_mutex_lock((dmosi_mutex_t)mutex);
}

/**
 * @brief DMOD Mutex_Unlock implementation using DMOSI
 *
 * @param mutex Mutex handle (as a dmosi_mutex_t) to unlock
 * @return int 0 on success, negative error code on failure
 */
int Dmod_Mutex_Unlock(void* mutex)
{
    return dmosi_mutex_unlock((dmosi_mutex_t)mutex);
}

#endif // !DMOSI_DONT_IMPLEMENT_DMOD_API && !DMOSI_DONT_IMPLEMENT_DMOD_API_MUTEX

//==============================================================================
//                              DMOD Semaphore API Implementation
//==============================================================================
#if !defined(DMOSI_DONT_IMPLEMENT_DMOD_API)

/**
 * @brief DMOD Semaphore_New implementation using DMOSI
 *
 * @param InitialValue Initial count for the semaphore
 * @param MaxCount Maximum count for the semaphore
 * @return void* Created semaphore handle (as a dmosi_semaphore_t), NULL on failure
 */
void* Dmod_Semaphore_New(uint32_t InitialValue, uint32_t MaxCount)
{
    return (void*)dmosi_semaphore_create(InitialValue, MaxCount);
}

/**
 * @brief DMOD Semaphore_Wait implementation using DMOSI
 *
 * Waits indefinitely (no timeout) since the DMOD Semaphore_Wait API has no
 * timeout parameter of its own.
 *
 * @param Semaphore Semaphore handle (as a dmosi_semaphore_t)
 * @param Count Number of semaphore units to take
 * @return int 0 on success, negative error code on failure
 */
int Dmod_Semaphore_Wait(void* Semaphore, uint32_t Count)
{
    return dmosi_semaphore_wait((dmosi_semaphore_t)Semaphore, Count, -1);
}

/**
 * @brief DMOD Semaphore_Post implementation using DMOSI
 *
 * @param Semaphore Semaphore handle (as a dmosi_semaphore_t)
 * @param Count Number of semaphore units to release
 * @return int 0 on success, negative error code on failure
 */
int Dmod_Semaphore_Post(void* Semaphore, uint32_t Count)
{
    return dmosi_semaphore_post((dmosi_semaphore_t)Semaphore, Count);
}

/**
 * @brief DMOD Semaphore_Delete implementation using DMOSI
 *
 * @param Semaphore Semaphore handle (as a dmosi_semaphore_t) to destroy
 */
void Dmod_Semaphore_Delete(void* Semaphore)
{
    dmosi_semaphore_destroy((dmosi_semaphore_t)Semaphore);
}

/**
 * @brief DMOD ThreadSleep implementation using DMOSI
 *
 * Overrides the weak busy-wait default in dmod so that a polling loop actually
 * leaves the scheduler's ready list while it waits, instead of holding the CPU
 * against every lower-priority thread (see Dmod_ThreadSleep in dmod_sal.h).
 *
 * @param Milliseconds Minimum time to sleep, in milliseconds; 0 yields.
 */
void Dmod_ThreadSleep(uint32_t Milliseconds)
{
    dmosi_thread_sleep(Milliseconds);
}

#endif // !DMOSI_DONT_IMPLEMENT_DMOD_API

//==============================================================================
//                              DMOD Environment API Implementation
//==============================================================================
#if !defined(DMOSI_DONT_IMPLEMENT_DMOD_API) && !defined(DMOSI_DONT_IMPLEMENT_DMOD_API_ENV)

/**
 * @brief DMOD environment API implementation using DMOSI
 *
 * This implementation provides the DMOD GetCurrentModuleNameEx API using the
 * underlying DMOSI process operations. It is only compiled when
 * DMOSI_DONT_IMPLEMENT_DMOD_API and DMOSI_DONT_IMPLEMENT_DMOD_API_ENV are not defined.
 *
 * @note This function prefers the name of the process's current foreground module (see
 *       dmosi_process_get_foreground_module) since that reflects whichever module's Main
 *       is actually executing, including nested/synchronous calls into other modules. It
 *       falls back to the process's own (spawn-time) module name if no foreground module
 *       is set, and to the provided default if no current process is available or neither
 *       name could be resolved.
 */

const char* Dmod_GetCurrentModuleNameEx(const char* Default)
{
    // Get the module name from the current thread's associated process
    dmosi_process_t current_process = dmosi_process_current();
    if (current_process != NULL) {
        // The foreground module reflects whichever context is currently executing within
        // this process (see dmosi_process_set_foreground_module), which is the correct
        // name to report when one module synchronously calls into another.
        Dmod_Context_t* foreground_module = dmosi_process_get_foreground_module(current_process);
        if (foreground_module != NULL) {
            const char* foreground_module_name = Dmod_GetName(foreground_module);
            if (foreground_module_name != NULL) {
                return foreground_module_name;
            }
        }

        const char* module_name = dmosi_process_get_module_name(current_process);
        if (module_name != NULL) {
            return module_name;
        }
    }
    return Default;
}

/**
 * @brief DMOD GetCurrentContext API implementation using DMOSI
 *
 * Resolves the current thread's associated process, then returns the Dmod_Context_t it was
 * linked to via dmosi_process_set_context() at spawn time (see dmod_spawn_module_internal).
 * Dmod_GetCurrentAllocatorNameEx()'s own (weak, dmod-side) implementation reads the context's
 * AllocatorName off of this - no need to duplicate that logic here.
 */
Dmod_Context_t* Dmod_GetCurrentContext(void)
{
    dmosi_process_t current_process = dmosi_process_current();
    if (current_process != NULL) {
        return dmosi_process_get_context(current_process);
    }
    return NULL;
}

#endif // !DMOSI_DONT_IMPLEMENT_DMOD_API && !DMOSI_DONT_IMPLEMENT_DMOD_API_ENV

//==============================================================================
//                              DMOD Process API Implementation
//==============================================================================
#if !defined(DMOSI_DONT_IMPLEMENT_DMOD_API) && !defined(DMOSI_DONT_IMPLEMENT_DMOD_API_PROC)

/**
 * @brief DMOD process API implementation using DMOSI
 *
 * This implementation provides the DMOD Exit API using the underlying
 * DMOSI process operations. It is only compiled when DMOSI_DONT_IMPLEMENT_DMOD_API
 * and DMOSI_DONT_IMPLEMENT_DMOD_API_PROC are not defined.
 *
 * @note This function attempts to kill the current process using dmosi_process_kill.
 *       For embedded systems without stdlib, it falls back to an infinite loop.
 */

void Dmod_Exit(int Status)
{
    dmosi_process_t current_process = dmosi_process_current();
    if (current_process != NULL) {
        dmosi_process_kill(current_process, Status);
    }
    
    // Log that the process is exiting
    DMOD_LOG_VERBOSE("Process exiting with status %d\n", Status);
    
    // For embedded systems without exit(), enter infinite loop
    // Note: Status value is passed to dmosi_process_kill if available
    while(1) {
        // Infinite loop as fallback for embedded systems
    }
}

/**
 * @brief Thread entry structure for spawned modules
 *
 * This structure holds the context and arguments needed to run a module
 * in a separate thread.
 */
typedef struct {
    Dmod_Context_t* context;
    int argc;
    char** argv;
} dmod_spawn_args_t;

/**
 * @brief Thread entry function for spawned modules
 *
 * This function is called in a new thread to run a module.
 *
 * @param arg Pointer to dmod_spawn_args_t structure
 */
static void dmod_spawn_thread_entry(void* arg)
{
    dmod_spawn_args_t* spawn_args = arg;
    if (spawn_args != NULL && spawn_args->context != NULL) {
        // The arguments are tagged with the name of the module, like everything it allocates: they
        // are freed here, before anything can release the module's memory in bulk.
        Dmod_Context_t* context = spawn_args->context;
        int argc = spawn_args->argc;
        char** argv = spawn_args->argv;
        Dmod_Free(spawn_args);

        // Run the module and get result
        int result = Dmod_Run(context, argc, argv);

        // Exit the process with the result code. This allows Dmod_GetProcessResult to retrieve the
        // exit status - and ends the process, which unloads the module (dmod_spawn_process_exited):
        // the same way it does when the process is killed, or when it crashes.
        Dmod_Exit(result);
    }
}

/**
 * @brief Exit callback of a process that runs a module: unloads the module
 *
 * The end of the process is what ends the life of the module it runs, however it ends: the
 * module returned from main(), the process was killed, or the system terminated it because
 * of a fault (see dmosi_process_fault()). It runs when the last thread of the process has
 * exited, so nothing of the module is executing any more - which is why the unload is forced:
 * a module whose process was cut short is still marked as running.
 *
 * (Unloading from the thread that ran the module is not an option: the memory of the thread
 * is tagged with the name of the module, and unloading it frees everything under that tag.)
 *
 * @param process Process that has terminated
 * @param exit_status Exit status of the process (unused)
 * @param arg Context of the module the process ran
 */
static void dmod_spawn_process_exited(dmosi_process_t process, int exit_status, void* arg)
{
    (void)exit_status;

    // Dmod_GetCurrentContext() can never hand back a dangling pointer to a context
    // that is about to be freed, should anything query it for this process again
    // before dmosi_process_destroy() runs (which happens much later, at reap time).
    dmosi_process_set_context(process, NULL);
    Dmod_Unload((Dmod_Context_t*)arg, true);
}

/**
 * @brief Translate a DMOD standard stream handle to a DMOSI stream index
 *
 * @param StdHandle One of DMOD_STDIN/DMOD_STDOUT/DMOD_STDERR/DMOD_STDLOG
 * @param Index Output stream index, valid only when this function returns true
 * @return bool true if StdHandle is a well-known standard stream handle
 */
static bool dmod_resolve_stream_index(void* StdHandle, dmosi_stream_index_t* Index)
{
    if (StdHandle == DMOD_STDIN) {
        *Index = DMOSI_STREAM_STDIN;
    } else if (StdHandle == DMOD_STDOUT) {
        *Index = DMOSI_STREAM_STDOUT;
    } else if (StdHandle == DMOD_STDERR) {
        *Index = DMOSI_STREAM_STDERR;
    } else if (StdHandle == DMOD_STDLOG) {
        *Index = DMOSI_STREAM_STDLOG;
    } else {
        return false;
    }
    return true;
}

/**
 * @brief Apply the requested stream redirections to a freshly created process
 *
 * @param process Process to configure
 * @param module_name Module name, used for error logging only
 * @param Streams Stream redirections to apply, may be NULL or empty
 * @return int 0 on success, negative error code on failure
 */
static int dmod_apply_stream_redirections(dmosi_process_t process, const char* module_name, const Dmod_StreamRedirections_t* Streams)
{
    if (Streams == NULL) {
        return 0;
    }

    for (size_t i = 0; i < Streams->Count; i++) {
        const Dmod_StreamRedirection_t* entry = &Streams->Entries[i];

        dmosi_stream_index_t index;
        if (!dmod_resolve_stream_index(entry->StdHandle, &index)) {
            DMOD_LOG_ERROR("Failed to spawn module '%s': unknown stream handle at index %zu\n", module_name, i);
            return -EINVAL;
        }

        if (dmosi_process_set_stream(process, index, entry->Path) != 0) {
            DMOD_LOG_ERROR("Failed to spawn module '%s': could not redirect stream %d\n", module_name, (int)index);
            return -EIO;
        }
    }

    return 0;
}

/**
 * @brief Helper function to spawn a module in a new process/thread
 *
 * This internal function handles the common logic for both Spawn and RunDetached.
 *
 * @param Context Module context to spawn
 * @param argc Number of arguments
 * @param argv Argument array
 * @param parent Parent process (NULL for detached, current for spawn)
 * @param Streams Stream redirections to apply to the new process, or NULL if none are needed
 * @return Dmod_Pid_t Process ID on success, negative error code on failure
 */
static Dmod_Pid_t dmod_spawn_module_internal(Dmod_Context_t* Context, int argc, char* argv[], dmosi_process_t parent, const Dmod_StreamRedirections_t* Streams)
{
    if (Context == NULL) {
        DMOD_LOG_ERROR("Failed to spawn module: Context is NULL\n");
        return -EINVAL;
    }

    // Get module name from Context - it's an error if not available
    const char* module_name = Dmod_GetName(Context);
    if (module_name == NULL) {
        DMOD_LOG_ERROR("Failed to spawn module: module name is NULL\n");
        return -EINVAL;
    }

    // Create a process, passing module_name directly for tracking and identification.
    // The process name and module name both use the module's name since the process
    // represents exactly this module.
    dmosi_process_t new_process = dmosi_process_create(module_name, module_name, parent);
    if (new_process == NULL) {
        DMOD_LOG_ERROR("Failed to create process for module '%s'\n", module_name);
        return -ENOMEM;
    }

    // Link the process to the context it is about to run, before its thread starts executing -
    // this lets Dmod_GetCurrentContext() (and through it, Dmod_GetCurrentAllocatorNameEx())
    // resolve correctly from the very first Dmod_Malloc call the module's own code makes.
    dmosi_process_set_context(new_process, Context);

    // Record the command (with arguments) this process was started with, so it can
    // later be inspected - e.g. displayed in a process listing (see dmell's ps command).
    // Prefer the args-based setter, which lets the backend build and store the joined
    // command line in a single allocation instead of needing an intermediate string
    // built (and freed) here - fall back to the module name alone when no argv was
    // given (e.g. Dmod_Spawn() called programmatically with argc == 0).
    if (argc > 0 && argv != NULL && argv[0] != NULL) {
        dmosi_process_set_command_args(new_process, argc, argv);
    } else {
        dmosi_process_set_command(new_process, module_name);
    }

    // Apply requested stream redirections before starting the module thread
    int stream_result = dmod_apply_stream_redirections(new_process, module_name, Streams);
    if (stream_result != 0) {
        dmosi_process_destroy(new_process);
        return (Dmod_Pid_t)stream_result;
    }

    // Get process ID
    dmosi_process_id_t pid = dmosi_process_get_id(new_process);

    // Allocate spawn args on heap using MallocEx for better tracking
    // Note: We create the process first to get the PID, then allocate spawn_args.
    // If allocation fails, we properly clean up the process before returning.
    dmod_spawn_args_t* spawn_args = Dmod_MallocEx(sizeof(dmod_spawn_args_t), module_name);
    if (spawn_args == NULL) {
        DMOD_LOG_ERROR("Failed to allocate spawn args for module '%s'\n", module_name);
        dmosi_process_destroy(new_process);
        return -ENOMEM;
    }

    spawn_args->context = Context;
    spawn_args->argc = argc;
    spawn_args->argv = argv;

    // The process unloads the module when it ends (see dmod_spawn_process_exited), whichever way
    // it ends. Registered before the thread exists, so there is no way to miss its end.
    dmosi_process_exit_callback_handle_t unload_handle =
        dmosi_process_register_exit_callback(new_process, dmod_spawn_process_exited, Context);
    if (unload_handle == NULL) {
        DMOD_LOG_ERROR("Failed to register the unload of module '%s' at the end of its process\n", module_name);
        Dmod_Free(spawn_args);
        dmosi_process_destroy(new_process);
        return -ENOMEM;
    }

    // Get stack size from Context header and add overhead for thread/module startup
    uint64_t stack_size = Dmod_GetStackSize(Context);
    if (stack_size == 0) {
        stack_size = DMOSI_DEFAULT_STACK_SIZE;
    }
    stack_size += DMOSI_THREAD_STACK_OVERHEAD;

    // A child process (parent != NULL, e.g. a command dmell runs in the
    // foreground) inherits the priority of whoever spawned it - it's meant
    // to run as an extension of that session. A detached/independent
    // process (parent == NULL, e.g. a systemd service) has no session to
    // inherit from and must use its own DMOD_PRIORITY instead, or every
    // detached module would silently run at its spawner's priority rather
    // than the one it was built with.
    int priority;
    if (parent != NULL) {
        priority = dmosi_thread_get_priority(NULL);
    } else {
        priority = (int)Dmod_GetPriority(Context);
    }
    if (priority == 0) {
        priority = DMOSI_DEFAULT_PRIORITY;
    }

    // Create a thread to run the module
    // The thread name uses the module's name since the thread is part of the new process/module.
    // The module name is stored in the process and retrieved via dmosi_thread_get_module_name.
    dmosi_thread_t thread = dmosi_thread_create(
        dmod_spawn_thread_entry,
        spawn_args,
        priority,
        (size_t)stack_size,
        module_name,  // Thread name: identifies the thread
        new_process   // Process: associate thread with the new process
    );

    if (thread == NULL) {
        DMOD_LOG_ERROR("Failed to create thread for module '%s'\n", module_name);
        // The caller unloads the module: it is not for the process to do it
        dmosi_process_unregister_exit_callback(new_process, unload_handle);
        Dmod_Free(spawn_args);
        dmosi_process_destroy(new_process);
        return -ENOMEM;
    }

    // Return PID immediately without waiting
    return (Dmod_Pid_t)pid;
}

/**
 * @brief Spawn a module in a new process/thread
 *
 * This function creates a new process and thread to run the specified module context.
 * It returns immediately with the process ID, without waiting for completion.
 *
 * @param Context Module context to spawn
 * @param argc Number of arguments
 * @param argv Argument array (MUST remain valid for the lifetime of the module execution)
 * @param Streams Stream redirections to apply to the spawned process, or NULL if none are needed
 * @return Dmod_Pid_t Process ID on success, negative error code on failure
 *
 * @warning The argv array and its contents must remain valid for the entire duration
 *          of the module's execution.
 */
Dmod_Pid_t Dmod_Spawn(Dmod_Context_t* Context, int argc, char* argv[], const Dmod_StreamRedirections_t* Streams)
{
    // Spawn with current process as parent
    dmosi_process_t current_process = dmosi_process_current();
    return dmod_spawn_module_internal(Context, argc, argv, current_process, Streams);
}

/**
 * @brief Run a module in a detached process/thread
 *
 * This function creates a new detached process and thread to run the specified module context.
 * It returns immediately with the process ID, without waiting for completion.
 * The process has no parent.
 *
 * @param Context Module context to run detached
 * @param argc Number of arguments
 * @param argv Argument array (MUST remain valid for the lifetime of the module execution)
 * @param Streams Stream redirections to apply to the detached process, or NULL if none are needed
 * @return Dmod_Pid_t Process ID on success, negative error code on failure
 *
 * @warning The argv array and its contents must remain valid for the entire duration
 *          of the module's execution since this function returns immediately while
 *          the module runs in a detached process/thread.
 */
Dmod_Pid_t Dmod_RunDetached(Dmod_Context_t* Context, int argc, char* argv[], const Dmod_StreamRedirections_t* Streams)
{
    // Spawn with NULL parent (detached)
    return dmod_spawn_module_internal(Context, argc, argv, NULL, Streams);
}

/**
 * @brief DMOD GetCurrentPid implementation using DMOSI
 *
 * @return Dmod_Pid_t ID of the calling thread's associated process, or
 *         -ENOSYS if no current process is available
 */
Dmod_Pid_t Dmod_GetCurrentPid(void)
{
    dmosi_process_t current_process = dmosi_process_current();
    if (current_process == NULL) {
        return (Dmod_Pid_t)-ENOSYS;
    }
    return (Dmod_Pid_t)dmosi_process_get_id(current_process);
}

/**
 * @brief DMOD SetForegroundModule/GetForegroundModule implementation using DMOSI
 *
 * Resolves Pid to its dmosi_process_t and stores/retrieves the foreground context directly
 * on that process (see dmosi_process_set_foreground_module/dmosi_process_get_foreground_module),
 * rather than in a separate lookup table as the DMOD weak fallback does.
 *
 * @param Pid Process ID whose foreground module to set
 * @param Context Context to mark as the foreground module, or NULL to clear it
 * @return int 0 on success, -ESRCH if @p Pid does not resolve to a process
 */
int Dmod_SetForegroundModule(Dmod_Pid_t Pid, Dmod_Context_t* Context)
{
    dmosi_process_t process = dmosi_process_find_by_id((dmosi_process_id_t)Pid);
    if (process == NULL) {
        return -ESRCH;
    }

    return dmosi_process_set_foreground_module(process, Context);
}

/**
 * @brief DMOD GetForegroundModule implementation using DMOSI
 *
 * @param Pid Process ID whose foreground module to retrieve
 * @return Dmod_Context_t* Foreground module context, or NULL if none is set
 *         or @p Pid does not resolve to a process
 */
Dmod_Context_t* Dmod_GetForegroundModule(Dmod_Pid_t Pid)
{
    dmosi_process_t process = dmosi_process_find_by_id((dmosi_process_id_t)Pid);
    if (process == NULL) {
        return NULL;
    }

    return dmosi_process_get_foreground_module(process);
}

/**
 * @brief DMOD ResolveStreamFile implementation using DMOSI
 *
 * @param Pid Process ID whose stream to resolve
 * @param StdHandle One of DMOD_STDIN/DMOD_STDOUT/DMOD_STDERR/DMOD_STDLOG, or any other
 *        handle, which is passed through unchanged
 * @return void* File handle bound to the stream, @p StdHandle unchanged if it is not a
 *         well-known standard stream handle, or NULL if @p Pid does not resolve to a process
 */
void* Dmod_ResolveStreamFile(Dmod_Pid_t Pid, void* StdHandle)
{
    dmosi_stream_index_t index;
    if (!dmod_resolve_stream_index(StdHandle, &index)) {
        // Not a well-known standard stream handle: pass it through unchanged
        return StdHandle;
    }

    dmosi_process_t process = dmosi_process_find_by_id((dmosi_process_id_t)Pid);
    if (process == NULL) {
        return NULL;
    }

    return dmosi_process_get_stream(process, index);
}

/**
 * @brief DMOD SetStreamFilePath implementation using DMOSI
 *
 * @param Pid Process ID whose stream to bind
 * @param StdHandle One of DMOD_STDIN/DMOD_STDOUT/DMOD_STDERR/DMOD_STDLOG
 * @param Path Path to the file to bind to the stream, or NULL to clear the binding
 * @return int 0 on success, -EINVAL if @p StdHandle is not a well-known standard stream
 *         handle, -ESRCH if @p Pid does not resolve to a process
 */
int Dmod_SetStreamFilePath(Dmod_Pid_t Pid, void* StdHandle, const char* Path)
{
    dmosi_stream_index_t index;
    if (!dmod_resolve_stream_index(StdHandle, &index)) {
        return -EINVAL;
    }

    dmosi_process_t process = dmosi_process_find_by_id((dmosi_process_id_t)Pid);
    if (process == NULL) {
        return -ESRCH;
    }

    return dmosi_process_set_stream(process, index, Path);
}

/**
 * @brief DMOD GetStreamRedirections implementation using DMOSI
 *
 * Collects every stream slot of @p Pid's process that currently has a path bound to it,
 * duplicating each path (via Dmod_StrDup) into @p OutEntries so the caller owns the
 * returned strings. On any failure partway through, previously duplicated paths are
 * freed before returning so no memory is leaked.
 *
 * @param Pid Process ID whose stream redirections to retrieve
 * @param OutEntries Array to fill with stream redirection entries (Path ownership
 *        transfers to the caller, must be freed with Dmod_Free)
 * @param MaxEntries Maximum number of entries @p OutEntries can hold
 * @param OutCount Set to the number of entries written, or 0 on failure
 * @return int 0 on success, -EINVAL on invalid arguments, -ESRCH if @p Pid does not
 *         resolve to a process, -ENOSPC if @p MaxEntries is too small, -ENOMEM on
 *         allocation failure
 */
int Dmod_GetStreamRedirections(Dmod_Pid_t Pid, Dmod_StreamRedirection_t* OutEntries, size_t MaxEntries, size_t* OutCount)
{
    if (OutCount == NULL) {
        return -EINVAL;
    }
    *OutCount = 0;

    if (MaxEntries > 0 && OutEntries == NULL) {
        return -EINVAL;
    }

    dmosi_process_t process = dmosi_process_find_by_id((dmosi_process_id_t)Pid);
    if (process == NULL) {
        return -ESRCH;
    }

    static void* const known_handles[DMOSI_STREAM_COUNT] = { DMOD_STDIN, DMOD_STDOUT, DMOD_STDERR, DMOD_STDLOG };

    size_t count = 0;
    for (dmosi_stream_index_t index = 0; index < DMOSI_STREAM_COUNT; index++) {
        const char* path = dmosi_process_get_stream_path(process, index);
        if (path == NULL) {
            continue;
        }
        if (count >= MaxEntries) {
            DMOD_LOG_ERROR("Dmod_GetStreamRedirections: OutEntries buffer too small (capacity %zu)\n", MaxEntries);
            // Free whatever we already duplicated before bailing out
            for (size_t i = 0; i < count; i++) {
                Dmod_Free((void*)OutEntries[i].Path);
            }
            *OutCount = 0;
            return -ENOSPC;
        }

        char* path_copy = Dmod_StrDup(path);
        if (path_copy == NULL) {
            for (size_t i = 0; i < count; i++) {
                Dmod_Free((void*)OutEntries[i].Path);
            }
            *OutCount = 0;
            return -ENOMEM;
        }

        OutEntries[count].StdHandle = known_handles[index];
        OutEntries[count].Path      = path_copy;
        count++;
    }

    *OutCount = count;
    return 0;
}

/**
 * @brief DMOD LockStdio implementation using DMOSI
 *
 * Locks the current process's stream slot backing @p StdHandle, if any. Non-standard
 * handles, and standard handles with no real file bound (e.g. the kernel-write/read
 * fallback), are passed through unchanged/unlocked since there is nothing to protect.
 *
 * @param StdHandle One of DMOD_STDIN/DMOD_STDOUT/DMOD_STDERR/DMOD_STDLOG, or any other
 *        handle, which is passed through unchanged
 * @return void* File handle now locked, @p StdHandle unchanged if not a well-known
 *         standard stream handle, or NULL if there is nothing to lock or locking failed
 */
void* Dmod_LockStdio(void* StdHandle)
{
    dmosi_stream_index_t index;
    if (dmod_resolve_stream_index(StdHandle, &index)) {
        // Fault handlers set this before doing anything else (see Dmod_SetForceKernelWrite)
        // specifically to skip dmosi_process_current() below - process/thread state may
        // already be corrupted in that context, and resolving it can fault a second time.
        // Returning NULL here routes the caller straight to its Dmod_WriteKernel fallback.
        //
        // An ISR takes the same route, for a different reason: everything below this
        // point is illegal from interrupt context. dmosi_process_current() resolves the
        // *current thread*, which has no meaning in an ISR, and dmosi_process_lock_stream()
        // plus the dmvfs write that follows take RTOS locks - under FreeRTOS that lands in
        // vPortEnterCritical(), whose configASSERT(VECTACTIVE == 0) halts the system on the
        // spot. Routing to Dmod_WriteKernel() instead keeps Dmod_Printf/DMOD_LOG_* usable
        // from a driver ISR; the text goes to the raw kernel log ring (dmlog) rather than
        // the process's stdout, which is the only place that can safely receive it here.
        if (Dmod_IsForceKernelWrite() || Dmod_IsInsideInterrupt()) {
            return NULL;
        }

        dmosi_process_t current_process = dmosi_process_current();
        if (current_process == NULL) {
            return NULL;
        }

        // Nothing to protect when the stream has no real file bound - the kernel-write/read
        // fallback used in that case is designed to be safe without locking (raw,
        // interrupt-safe syscalls). Only take the lock when there's an actual FILE* that a
        // concurrent/re-entrant caller could otherwise race on.
        void* handle = dmosi_process_get_stream(current_process, index);
        if (handle == NULL) {
            return NULL;
        }

        if (dmosi_process_lock_stream(current_process, index) != 0) {
            return NULL;
        }
        return handle;
    }

    // Not a well-known standard stream handle: nothing to lock, pass it through unchanged
    return StdHandle;
}

/**
 * @brief DMOD UnlockStdio implementation using DMOSI
 *
 * @param StdHandle One of DMOD_STDIN/DMOD_STDOUT/DMOD_STDERR/DMOD_STDLOG; any other
 *        handle is a no-op
 */
void Dmod_UnlockStdio(void* StdHandle)
{
    dmosi_stream_index_t index;
    if (dmod_resolve_stream_index(StdHandle, &index)) {
        dmosi_process_t current_process = dmosi_process_current();
        if (current_process != NULL) {
            dmosi_process_unlock_stream(current_process, index);
        }
    }
}

#endif // !DMOSI_DONT_IMPLEMENT_DMOD_API && !DMOSI_DONT_IMPLEMENT_DMOD_API_PROC

//==============================================================================
//                              DMOD Time API Implementation
//==============================================================================
#if !defined(DMOSI_DONT_IMPLEMENT_DMOD_API) && !defined(DMOSI_DONT_IMPLEMENT_DMOD_API_TIME)

/**
 * @brief DMOD uptime implementation using DMOSI
 *
 * This implementation provides the DMOD GetUptime API using the underlying
 * DMOSI tick-count operation. It is only compiled when DMOSI_DONT_IMPLEMENT_DMOD_API
 * and DMOSI_DONT_IMPLEMENT_DMOD_API_TIME are not defined.
 *
 * @note The tick count is assumed to represent milliseconds, which is the
 *       typical RTOS configuration (1 ms per tick).
 */

Dmod_Timestamp_t Dmod_GetUptime(void)
{
    return (Dmod_Timestamp_t)dmosi_get_tick_count();
}

#endif // !DMOSI_DONT_IMPLEMENT_DMOD_API && !DMOSI_DONT_IMPLEMENT_DMOD_API_TIME
