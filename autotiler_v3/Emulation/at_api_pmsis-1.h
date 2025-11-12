/*
 * Copyright (C) 2019 GreenWaves Technologies
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef __AT__AT_API_PMSIS_H__
#define __AT__AT_API_PMSIS_H__

#include "pmsis.h"
#include <bsp/bsp.h>
#include "bsp/ram/hyperram.h"
#include "bsp/ram/spiram.h"
#include "bsp/flash/hyperflash.h"
#include "bsp/flash/spiflash.h"
#ifdef __GAP9__
#include "bsp/flash/mram.h"
#ifdef __FREERTOS__
#include "pmsis/cluster/dma/cl_dma_decompressor.h"
#endif
#endif
#include "bsp/fs.h"


/*
 * Utils
 */

#define AT_COREID()        __builtin_pulp_CoreId()
#define AT_CLUSTERID()     __builtin_pulp_ClusterId()
#define AT_NCORE()         __builtin_pulp_CoreCount()

static inline void gap_fc_starttimer()
{
  pi_perf_conf(1<<PI_PERF_CYCLES);
  pi_perf_fc_start();
}

static inline void gap_fc_resethwtimer()
{
  pi_perf_fc_reset();
}

static inline uint32_t gap_fc_readhwtimer()
{
  return pi_perf_fc_read(PI_PERF_CYCLES);
}

static inline void gap_cl_starttimer()
{
  pi_perf_conf(1<<PI_PERF_CYCLES);
  pi_perf_cl_start();
}

static inline void gap_cl_resethwtimer()
{
  pi_perf_cl_reset();
}

static inline uint32_t gap_cl_readhwtimer()
{
  return pi_perf_cl_read(PI_PERF_CYCLES);
}


typedef pi_fs_file_t * AT_SWITCH_FILE_T;
typedef struct
{
    struct pi_fs_conf conf;
    struct pi_device fs;
} AT_SWITCH_FS_T;

static inline int32_t __at_switch_writeat_cl(pi_fs_file_t *file, uint32_t index,
                                        void *buffer, uint32_t size)
{
    pi_cl_fs_req_t evt;
    pi_cl_fs_copy(file, index, buffer, size, 0, &evt);
    return pi_cl_fs_wait(&evt);
}

#define AT_FS_SEMIHOST_INIT(__FS)                             \
do {                                                \
    pi_fs_conf_init(&__FS.conf);                    \
    __FS.conf.type = PI_FS_HOST;                    \
    pi_open_from_conf(&__FS.fs, &__FS.conf);        \
    pi_fs_mount(&__FS.fs);                          \
} while (0)
#define AT_FS_SEMIHOST_DEINIT(__FS)                              pi_fs_unmount(&__FS.fs)
#define AT_FS_SEMIHOST_OPEN_READ(__FS, __NAME)                   pi_fs_open(&__FS.fs, __NAME, PI_FS_FLAGS_READ)
#define AT_FS_SEMIHOST_OPEN_WRITE(__FS, __NAME)                  pi_fs_open(&__FS.fs, __NAME, PI_FS_FLAGS_WRITE)
#define AT_FS_SEMIHOST_CLOSE(__FD)                               pi_fs_close(__FD)
#define AT_FS_SEMIHOST_SEEK(__FD, __POS)                         pi_fs_seek(__FD, (__POS))
#define AT_FS_SEMIHOST_READ(__FD, __BUF, __LEN)                  pi_fs_read(__FD, (void *)(__BUF), (__LEN))
#define AT_FS_SEMIHOST_WRITE(__FD, __BUF, __LEN)                 pi_fs_write(__FD, (void *)(__BUF), (__LEN))
#define AT_FS_SEMIHOST_WRITEATCLUSTER(__FD, __POS, __BUF, __LEN) __at_switch_writeat_cl(__FD, __POS, __BUF, __LEN)


/*
 * Allocators
 */

#define AT_DEFAULTRAM_ALLOC(dev,size) ({ uint32_t ptr; int err = pi_ram_alloc((dev), &ptr, (size)); if (!err && ptr == 0) err = pi_ram_alloc((dev), &ptr, (size)); if (err) ptr = 0; ptr; })

#define AT_DEFAULTRAM_FREE(dev,ptr,size) pi_ram_free((dev), (ptr), (size))


#define AT_HYPERRAM_ALLOC(dev,size) ({ uint32_t ptr; int err = pi_ram_alloc((dev), &ptr, (size)); if (!err && ptr == 0) err = pi_ram_alloc((dev), &ptr, (size)); if (err) ptr = 0; ptr; })

#define AT_HYPERRAM_FREE(dev,ptr,size) pi_ram_free((dev), (ptr), (size))

#define AT_QSPIRAM_ALLOC(dev,size) ({ uint32_t ptr; int err = pi_ram_alloc((dev), &ptr, (size)); if (!err && ptr == 0) err = pi_ram_alloc((dev), &ptr, (size)); if (err) ptr = 0; ptr; })

#define AT_QSPIRAM_FREE(dev,ptr,size) pi_ram_free((dev), (ptr), (size))

#define AT_OSPIRAM_ALLOC(dev,size) ({ uint32_t ptr; int err = pi_ram_alloc((dev), &ptr, (size)); if (!err && ptr == 0) err = pi_ram_alloc((dev), &ptr, (size)); if (err) ptr = 0; ptr; })

#define AT_OSPIRAM_FREE(dev,ptr,size) pi_ram_free((dev), (ptr), (size))

#define AT_L2_ALLOC(dev,size) pi_l2_malloc(size)

#define AT_L2_FREE(dev,ptr,size) pi_l2_free((ptr), (size))


#define AT_L1_ALLOC(dev,size) pi_l1_malloc(dev, size)

#define AT_L1_FREE(dev,ptr,size) pi_l1_free(dev, (ptr), (size))


/*
 * DEFAULT RAM: According to the BSP
 */

typedef struct pi_default_ram_conf AT_DEFAULTRAM_CONF_T;
typedef struct pi_device     AT_DEFAULTRAM_T;
typedef uint32_t             AT_DEFAULTRAM_EXT_ADDR_TYPE;
typedef void *               AT_DEFAULTRAM_LOC_ADDR_TYPE;
typedef pi_evt_t            AT_DEFAULTRAM_FC_EVENT;
typedef pi_cl_ram_req_t         AT_DEFAULTRAM_CL_EVENT;
typedef uint32_t             AT_DEFAULTRAM_POINTER;
typedef char *               AT_DEFAULTRAM_INT_ADDR_TYPE;

#define AT_DEFAULTRAM_EXT2LOC 0
#define AT_DEFAULTRAM_LOC2EXT 1

#define AT_DEFAULTRAM_CONF_INIT(dev,type,name) \
  pi_default_ram_conf_init(dev)

#define AT_DEFAULTRAM_OPEN(dev,conf,err) \
  do { pi_open_from_conf((dev), (conf)); *(err) = pi_ram_open(dev); } while(0)

#define AT_DEFAULTRAM_CLOSE(dev) \
  pi_ram_close(dev)

#define AT_DEFAULTRAM_FC_COPY(dev,ext,loc,size,dir,event) \
  pi_ram_copy_async(dev, (AT_DEFAULTRAM_EXT_ADDR_TYPE)(ext), (AT_DEFAULTRAM_LOC_ADDR_TYPE)(loc), (size), !(dir), pi_evt_sig_init(event))

#define AT_DEFAULTRAM_FC_COPY2D(dev,ext,loc,size,stride,len,dir,event) \
  pi_ram_copy_2d_async(dev, (AT_DEFAULTRAM_EXT_ADDR_TYPE)(ext), (AT_DEFAULTRAM_LOC_ADDR_TYPE)(loc), (size), (stride), (len), !(dir), pi_evt_sig_init(event))

#define AT_DEFAULTRAM_FC_WAIT(dev,event) \
  pi_evt_wait(event)

#define AT_DEFAULTRAM_CL_COPY(dev,ext,loc,size,dir,event) \
  pi_cl_ram_copy(dev, (AT_DEFAULTRAM_EXT_ADDR_TYPE)(ext), (AT_DEFAULTRAM_LOC_ADDR_TYPE)(loc), (size), !(dir), (event))

#define AT_DEFAULTRAM_CL_COPY2D(dev,ext,loc,size,stride,len,dir,event) \
  pi_cl_ram_copy_2d(dev, (AT_DEFAULTRAM_EXT_ADDR_TYPE)(ext), (AT_DEFAULTRAM_LOC_ADDR_TYPE)(loc), (size), (stride), (len), !(dir), (event))

#define AT_DEFAULTRAM_CL_WAIT(dev,event) \
  pi_cl_ram_copy_wait(event)

/*
 * DEFAULT flash
 */
typedef struct pi_mx25u51245g_data{
    struct pi_device octospi_device;
    // Used for communications with mx25u through udma
    uint16_t udma_buffer[2];

    // Waiting queue for common operations (only 1 is handled at the same time)
    pi_task_t *waiting_first;
    pi_task_t *waiting_last;

    // Task to be enqueued when the on-going operation is done
    pi_task_t *pending_task;

    // Waiting queue for erase operation (only 1 is handled at the same time) as it needs a
    // second level FSM
    pi_task_t *erase_waiting_first;
    pi_task_t *erase_waiting_last;

    // Task to be enqueued when the on-going erase operation is done
    pi_task_t *erase_task;

    // Task used for internal FSM scheduling for common operations
    pi_task_t task;

    // Task used for internal second-level FSM scheduling (for erase operation)
    pi_task_t task2;

    // Description of on-going task for common operations. The FSM will keep executing
    // until this operation is done
    uint32_t pending_octospi_addr;
    uint32_t pending_data;
    uint32_t pending_size;

    // Description of on-going task for erase operation. The FSM will keep executing
    // until this operation is done
    uint32_t pending_erase_octospi_addr;
    uint32_t pending_erase_size;

    uint8_t reentrance_cnt; // Count how many time the device has been openened 

} pi_mx25u51245g_data_t;
typedef struct pi_mx25u51245g_conf
{
  struct pi_flash_conf flash;   /*!<  Generic flash configuration. */
  pi_mx25u51245g_data_t* data;  /*!<  Pointer to unique mx25 data content */
  int spi_itf;                  /*!<  SPI interface where the RAM is
                                      connected. */
  int spi_cs;                   /*!<  Chip select where the RAM is connected. */
  int xip_en;
  uint32_t size;
  uint32_t baudrate;            /*!<  Baudrate (in bytes/second). */
  uint32_t mba;                 /*!<  Mapping base address for the sub IP to 
                                      auto choose CS based on input address */
  uint16_t sector_size;         //!<  Sector size
}pi_mx25u51245g_conf_t;
// Use mx25 to be default spi flash
#define pi_default_flash_conf pi_mx25u51245g_conf
//#define pi_default_flash_conf_init pi_mx25u51245g_conf_init

#define AT_DEFAULTFLASH_TYPE 1

typedef struct pi_default_flash_conf AT_DEFAULTFLASH_CONF_T;
typedef struct pi_device       AT_DEFAULTFLASH_T;
typedef uint32_t               AT_DEFAULTFLASH_EXT_ADDR_TYPE;
typedef void *                 AT_DEFAULTFLASH_LOC_ADDR_TYPE;
typedef pi_cl_ram_req_t           AT_DEFAULTFLASH_EVENT;

#define AT_DEFAULTFLASH_EXT2LOC 0
#define AT_DEFAULTFLASH_LOC2EXT 1

#define AT_DEFAULTFLASH_CONF_INIT(dev,type,name) \
  pi_default_flash_conf_init(dev)

#define AT_DEFAULTFLASH_OPEN(dev,conf,err) \
  do { pi_open_from_conf((dev), (conf)); *(err) = pi_flash_open(dev); } while(0)

#define AT_DEFAULTFLASH_CLOSE(dev) \
  pi_flash_close(dev)

// TODO not yet supported
#define AT_DEFAULTFLASH_COPY(dev,ext,loc,size,dir,event)

// TODO not yet supported
#define AT_DEFAULTFLASH_COPY2D(dev,ext,loc,size,stride,len,dir,event)

// TODO not yet supported
#define AT_DEFAULTFLASH_WAIT(dev,event)



/*
 * Default flash FS
 */

#define AT_DEFAULTFLASH_FS_TYPE 1

typedef struct pi_fs_conf AT_DEFAULTFLASH_FS_CONF_T;

typedef struct
{
  struct pi_device fs;
  struct pi_device default_flash;
  pi_fs_file_t *file;
} AT_DEFAULTFLASH_FS_T;

typedef unsigned int AT_DEFAULTFLASH_FS_EXT_ADDR_TYPE;
typedef void *AT_DEFAULTFLASH_FS_INT_ADDR_TYPE;
typedef pi_evt_t AT_DEFAULTFLASH_FS_FC_EVENT;
typedef pi_cl_fs_req_t AT_DEFAULTFLASH_FS_CL_EVENT;

static inline void __at_default_flash_fs_open(AT_DEFAULTFLASH_FS_T *file, int is_write, struct pi_fs_conf *conf, const char *filename, int *err)
{
  struct pi_default_flash_conf default_flash_conf;
  pi_default_flash_conf_init(&default_flash_conf);
  pi_open_from_conf(&file->default_flash, &default_flash_conf);
  if (pi_flash_open(&file->default_flash))
  {
    *err = -1;
    return;
  }
  conf->flash = &file->default_flash;

  // Always force host FS for now in case we open for writing since readfs only supports reading
  if (is_write)
    conf->type = PI_FS_HOST;
  else
    conf->type = PI_FS_READ_ONLY;

#ifdef __FLASH_FS_SEMIHOST__
  conf->type = PI_FS_HOST;
#endif

  pi_open_from_conf(&file->fs, conf);
  if (pi_fs_mount(&file->fs))
  {
    pi_flash_close(&file->default_flash);
    *err = -2;
    return;
  }
  if (filename) {
  file->file = pi_fs_open(&file->fs, filename, is_write ? PI_FS_FLAGS_WRITE : 0);
  if (file->file == NULL)
  {
    pi_fs_unmount(&file->fs);
    pi_flash_close(&file->default_flash);
    *err = -3;
    return;
  }
  
    if (is_write)
      file->file->size = 4*1024*1024;
  }
  *err = 0;
}

static inline void __at_default_flash_file_open(AT_DEFAULTFLASH_FS_T *file, int is_write, const char *filename, int *err)

{
  file->file = pi_fs_open(&file->fs, filename, is_write ? PI_FS_FLAGS_WRITE : 0);
  if (file->file == NULL)
  {
    *err = -1;
    return;
  }

  if (is_write)
    file->file->size = 4*1024*1024;
  *err = 0;
}

static inline void __at_default_flash_fs_close(AT_DEFAULTFLASH_FS_T *file)
{
  pi_fs_close(file->file);
  pi_fs_unmount(&file->fs);
  pi_flash_close(&file->default_flash);
}

#define AT_DEFAULTFLASH_FS_EXT2LOC 0
#define AT_DEFAULTFLASH_FS_LOC2EXT 1

#define AT_DEFAULTFLASH_FS_CONF_INIT(dev,type,name) \
  pi_fs_conf_init(dev)

#define AT_DEFAULTFLASH_FS_OPEN(file,conf,filename,err) \
  __at_default_flash_fs_open(file, 0, conf, filename, err)

#define AT_DEFAULTFLASH_FS_OPEN_WRITE(file,conf,filename,err) \
  __at_default_flash_fs_open(file, 1, conf, filename, err)

#define AT_FLASH_FILE_OPEN(file,is_write,filename,err) \
  __at_default_flash_file_open((AT_DEFAULTFLASH_FS_T *) file, is_write, filename, err)

#define AT_FLASH_FILE_CLOSE(file) \
  pi_flash_close(&((AT_DEFAULTFLASH_FS_T *) file)->default_flash);

#define AT_DEFAULTFLASH_FS_OPEN_SET_SIZE(file, size) \
  file->file->size = size

#define AT_DEFAULTFLASH_FS_CLOSE(file) \
  __at_default_flash_fs_close(file)

#define AT_DEFAULTFLASH_FS_FC_COPY(fs,ext,loc,size,dir,event) \
  pi_fs_copy_async((fs)->file, ext, loc, size, !(dir), pi_evt_sig_init(event))

#define AT_DEFAULTFLASH_FS_FC_COPY2D(fs,ext,loc,size,stride,len,dir,event) \
  pi_fs_copy_2d_async((fs)->file, ext, loc, size, stride, len, !(dir), pi_evt_sig_init(event))

#define AT_DEFAULTFLASH_FS_FC_WAIT(file,event) \
  pi_evt_wait(event)

#define AT_DEFAULTFLASH_FS_CL_COPY(fs,ext,loc,size,dir,event) \
  pi_cl_fs_copy((fs)->file, ext, loc, size, !(dir), event)

#define AT_DEFAULTFLASH_FS_CL_COPY2D(fs,ext,loc,size,stride,len,dir,event) \
  pi_cl_fs_copy_2d((fs)->file, ext, loc, size, stride, len, !(dir), event)

#define AT_DEFAULTFLASH_FS_CL_WAIT(file,event) \
  pi_cl_fs_wait(event)

/*
 * Hyperram
 */

#define AT_SPIRAM_TYPE 0

typedef struct pi_hyperram_conf AT_HYPERRAM_CONF_T;
typedef struct pi_device     AT_HYPERRAM_T;
typedef uint32_t             AT_HYPERRAM_EXT_ADDR_TYPE;
typedef void *               AT_HYPERRAM_LOC_ADDR_TYPE;
typedef pi_evt_t            AT_HYPERRAM_FC_EVENT;
typedef pi_cl_ram_req_t         AT_HYPERRAM_CL_EVENT;
typedef uint32_t             AT_HYPERRAM_POINTER;
typedef char *               AT_HYPERRAM_INT_ADDR_TYPE;

#define AT_HYPERRAM_EXT2LOC 0
#define AT_HYPERRAM_LOC2EXT 1

#define AT_HYPERRAM_CONF_INIT(dev,type,name) \
  pi_hyperram_conf_init(dev)

#define AT_HYPERRAM_OPEN(dev,conf,err) \
  do { pi_open_from_conf((dev), (conf)); *(err) = pi_ram_open(dev); } while(0)

#define AT_HYPERRAM_CLOSE(dev) \
  pi_ram_close(dev)

#define AT_HYPERRAM_FC_COPY(dev,ext,loc,size,dir,event) \
  pi_ram_copy_async(dev, (AT_HYPERRAM_EXT_ADDR_TYPE)(ext), (AT_HYPERRAM_LOC_ADDR_TYPE)(loc), (size), !(dir), pi_evt_sig_init(event))

#define AT_HYPERRAM_FC_COPY2D(dev,ext,loc,size,stride,len,dir,event) \
  pi_ram_copy_2d_async(dev, (AT_HYPERRAM_EXT_ADDR_TYPE)(ext), (AT_HYPERRAM_LOC_ADDR_TYPE)(loc), (size), (stride), (len), !(dir), pi_evt_sig_init(event))

#define AT_HYPERRAM_FC_WAIT(dev,event) \
  pi_evt_wait(event)

#define AT_HYPERRAM_CL_COPY(dev,ext,loc,size,dir,event) \
  pi_cl_ram_copy(dev, (AT_HYPERRAM_EXT_ADDR_TYPE)(ext), (AT_HYPERRAM_LOC_ADDR_TYPE)(loc), (size), !(dir), (event))

#define AT_HYPERRAM_CL_COPY2D(dev,ext,loc,size,stride,len,dir,event) \
  pi_cl_ram_copy_2d(dev, (AT_HYPERRAM_EXT_ADDR_TYPE)(ext), (AT_HYPERRAM_LOC_ADDR_TYPE)(loc), (size), (stride), (len), !(dir), (event))

#define AT_HYPERRAM_CL_WAIT(dev,event) \
  pi_cl_ram_copy_wait(event)


/*
 * Hyperflash
 */

#define AT_HYPERFLASH_TYPE 1

typedef struct pi_hyperflash_conf AT_HYPERFLASH_CONF_T;
typedef struct pi_device       AT_HYPERFLASH_T;
typedef uint32_t               AT_HYPERFLASH_EXT_ADDR_TYPE;
typedef void *                 AT_HYPERFLASH_LOC_ADDR_TYPE;
typedef pi_cl_ram_req_t           AT_HYPERFLASH_EVENT;

#define AT_HYPERFLASH_EXT2LOC 0
#define AT_HYPERFLASH_LOC2EXT 1

#define AT_HYPERFLASH_CONF_INIT(dev,type,name) \
  pi_hyperflash_conf_init(dev)

#define AT_HYPERFLASH_OPEN(dev,conf,err) \
  do { pi_open_from_conf((dev), (conf)); *(err) = pi_flash_open(dev); } while(0)

#define AT_HYPERFLASH_CLOSE(dev) \
  pi_flash_close(dev)

// TODO not yet supported
#define AT_HYPERFLASH_COPY(dev,ext,loc,size,dir,event)

// TODO not yet supported
#define AT_HYPERFLASH_COPY2D(dev,ext,loc,size,stride,len,dir,event)

// TODO not yet supported
#define AT_HYPERFLASH_WAIT(dev,event)



/*
 * Hyperflash FS
 */

#define AT_HYPERFLASH_FS_TYPE 1

typedef struct pi_fs_conf AT_HYPERFLASH_FS_CONF_T;

typedef struct
{
  struct pi_device fs;
  struct pi_device hyperflash;
  pi_fs_file_t *file;
} AT_HYPERFLASH_FS_T;

typedef unsigned int AT_HYPERFLASH_FS_EXT_ADDR_TYPE;
typedef void *AT_HYPERFLASH_FS_INT_ADDR_TYPE;
typedef pi_evt_t AT_HYPERFLASH_FS_FC_EVENT;
typedef pi_cl_fs_req_t AT_HYPERFLASH_FS_CL_EVENT;

static inline void __at_hyperflash_fs_open(AT_HYPERFLASH_FS_T *file, int is_write, struct pi_fs_conf *conf, const char *filename, int *err)
{
  struct pi_hyperflash_conf hyperflash_conf;
  pi_hyperflash_conf_init(&hyperflash_conf);
  pi_open_from_conf(&file->hyperflash, &hyperflash_conf);
  if (pi_flash_open(&file->hyperflash))
  {
    *err = -1;
    return;
  }
  conf->flash = &file->hyperflash;

  // Always force host FS for now in case we open for writing since readfs only supports reading
  if (is_write)
    conf->type = PI_FS_HOST;
  else
    conf->type = PI_FS_READ_ONLY;

#ifdef __FLASH_FS_SEMIHOST__
  conf->type = PI_FS_HOST;
#endif

  pi_open_from_conf(&file->fs, conf);
  if (pi_fs_mount(&file->fs))
  {
    pi_flash_close(&file->hyperflash);
    *err = -2;
    return;
  }
  if (filename) {
  file->file = pi_fs_open(&file->fs, filename, is_write ? PI_FS_FLAGS_WRITE : 0);
  if (file->file == NULL)
  {
    pi_fs_unmount(&file->fs);
    pi_flash_close(&file->hyperflash);
    *err = -3;
    return;
  }

  if (is_write)
    file->file->size = 4*1024*1024;
  }
  *err = 0;
}

static inline void __at_hyperflash_fs_close(AT_HYPERFLASH_FS_T *file)
{
  pi_fs_close(file->file);
  pi_fs_unmount(&file->fs);
  pi_flash_close(&file->hyperflash);
}

#define AT_HYPERFLASH_FS_EXT2LOC 0
#define AT_HYPERFLASH_FS_LOC2EXT 1

#define AT_HYPERFLASH_FS_CONF_INIT(dev,type,name) \
  pi_fs_conf_init(dev)

#define AT_HYPERFLASH_FS_OPEN(file,conf,filename,err) \
  __at_hyperflash_fs_open(file, 0, conf, filename, err)

#define AT_HYPERFLASH_FS_OPEN_WRITE(file,conf,filename,err) \
  __at_hyperflash_fs_open(file, 1, conf, filename, err)

#define AT_HYPERFLASH_FS_OPEN_SET_SIZE(file, size) \
  file->file->size = size

#define AT_HYPERFLASH_FS_CLOSE(file) \
  __at_hyperflash_fs_close(file)

#define AT_HYPERFLASH_FS_FC_COPY(fs,ext,loc,size,dir,event) \
  pi_fs_copy_async((fs)->file, ext, loc, size, !(dir), pi_evt_sig_init(event))

#define AT_HYPERFLASH_FS_FC_COPY2D(fs,ext,loc,size,stride,len,dir,event) \
  pi_fs_copy_2d_async((fs)->file, ext, loc, size, stride, len, !(dir), pi_evt_sig_init(event))

#define AT_HYPERFLASH_FS_FC_WAIT(file,event) \
  pi_evt_wait(event)

#define AT_HYPERFLASH_FS_CL_COPY(fs,ext,loc,size,dir,event) \
  pi_cl_fs_copy((fs)->file, ext, loc, size, !(dir), event)

#define AT_HYPERFLASH_FS_CL_COPY2D(fs,ext,loc,size,stride,len,dir,event) \
  pi_cl_fs_copy_2d((fs)->file, ext, loc, size, stride, len, !(dir), event)

#define AT_HYPERFLASH_FS_CL_WAIT(file,event) \
  pi_cl_fs_wait(event)


/*
 * Spiram
 */

#define AT_QSPIRAM_TYPE 0

typedef struct pi_spiram_conf   AT_QSPIRAM_CONF_T;
typedef struct pi_device        AT_QSPIRAM_T;
typedef uint32_t                AT_QSPIRAM_EXT_ADDR_TYPE;
typedef void *                  AT_QSPIRAM_LOC_ADDR_TYPE;
typedef pi_evt_t               AT_QSPIRAM_FC_EVENT;
typedef pi_cl_ram_req_t         AT_QSPIRAM_CL_EVENT;
typedef uint32_t                AT_QSPIRAM_POINTER;
typedef char *                  AT_QSPIRAM_INT_ADDR_TYPE;

#define AT_QSPIRAM_EXT2LOC 0
#define AT_QSPIRAM_LOC2EXT 1

#define AT_QSPIRAM_CONF_INIT(dev,type,name) \
  pi_spiram_conf_init(dev)

#define AT_QSPIRAM_OPEN(dev,conf,err) \
  do { pi_open_from_conf((dev), (conf)); *(err) = pi_ram_open(dev); } while(0)

#define AT_QSPIRAM_CLOSE(dev) \
  pi_ram_close(dev)

#define AT_QSPIRAM_FC_COPY(dev,ext,loc,size,dir,event) \
  pi_ram_copy_async(dev, (AT_QSPIRAM_EXT_ADDR_TYPE)(ext), (AT_QSPIRAM_LOC_ADDR_TYPE)(loc), (size), !(dir), pi_evt_sig_init(event))

#define AT_QSPIRAM_FC_COPY2D(dev,ext,loc,size,stride,len,dir,event) \
  pi_ram_copy_2d_async(dev, (AT_QSPIRAM_EXT_ADDR_TYPE)(ext), (AT_QSPIRAM_LOC_ADDR_TYPE)(loc), (size), (stride), (len), !(dir), pi_evt_sig_init(event))

#define AT_QSPIRAM_FC_WAIT(dev,event) \
  pi_evt_wait(event)

#define AT_QSPIRAM_CL_COPY(dev,ext,loc,size,dir,event) \
  pi_cl_ram_copy(dev, (AT_QSPIRAM_EXT_ADDR_TYPE)(ext), (AT_QSPIRAM_LOC_ADDR_TYPE)(loc), (size), !(dir), (event))

#define AT_QSPIRAM_CL_COPY2D(dev,ext,loc,size,stride,len,dir,event) \
  pi_cl_ram_copy_2d(dev, (AT_QSPIRAM_EXT_ADDR_TYPE)(ext), (AT_QSPIRAM_LOC_ADDR_TYPE)(loc), (size), (stride), (len), !(dir), (event))

#define AT_QSPIRAM_CL_WAIT(dev,event) \
  pi_cl_ram_copy_wait(event)


/*
 * OctaSpiram
 */

#ifdef __GAP9__
#define AT_OSPIRAM_TYPE 0

typedef struct pi_aps256xxn_conf   AT_OSPIRAM_CONF_T;
typedef struct pi_device        AT_OSPIRAM_T;
typedef uint32_t                AT_OSPIRAM_EXT_ADDR_TYPE;
typedef void *                  AT_OSPIRAM_LOC_ADDR_TYPE;
typedef pi_evt_t               AT_OSPIRAM_FC_EVENT;
typedef pi_cl_ram_req_t         AT_OSPIRAM_CL_EVENT;
typedef uint32_t                AT_OSPIRAM_POINTER;
typedef char *                  AT_OSPIRAM_INT_ADDR_TYPE;

#define AT_OSPIRAM_EXT2LOC 0
#define AT_OSPIRAM_LOC2EXT 1

#define AT_OSPIRAM_CONF_INIT(dev,type,name) \
  pi_aps25xxxn_conf_init(dev)

#define AT_OSPIRAM_OPEN(dev,conf,err) \
  do { pi_open_from_conf((dev), (conf)); *(err) = pi_ram_open(dev); } while(0)

#define AT_OSPIRAM_CLOSE(dev) \
  pi_ram_close(dev)

#define AT_OSPIRAM_FC_COPY(dev,ext,loc,size,dir,event) \
  pi_ram_copy_async(dev, (AT_OSPIRAM_EXT_ADDR_TYPE)(ext), (AT_OSPIRAM_LOC_ADDR_TYPE)(loc), (size), !(dir), pi_evt_sig_init(event))

#define AT_OSPIRAM_FC_COPY2D(dev,ext,loc,size,stride,len,dir,event) \
  pi_ram_copy_2d_async(dev, (AT_OSPIRAM_EXT_ADDR_TYPE)(ext), (AT_OSPIRAM_LOC_ADDR_TYPE)(loc), (size), (stride), (len), !(dir), pi_evt_sig_init(event))

#define AT_OSPIRAM_FC_WAIT(dev,event) \
  pi_evt_wait(event)

#define AT_OSPIRAM_CL_COPY(dev,ext,loc,size,dir,event) \
  pi_cl_ram_copy(dev, (AT_OSPIRAM_EXT_ADDR_TYPE)(ext), (AT_OSPIRAM_LOC_ADDR_TYPE)(loc), (size), !(dir), (event))

#define AT_OSPIRAM_CL_COPY2D(dev,ext,loc,size,stride,len,dir,event) \
  pi_cl_ram_copy_2d(dev, (AT_OSPIRAM_EXT_ADDR_TYPE)(ext), (AT_OSPIRAM_LOC_ADDR_TYPE)(loc), (size), (stride), (len), !(dir), (event))

#define AT_OSPIRAM_CL_WAIT(dev,event) \
  pi_cl_ram_copy_wait(event)
#endif

/*
 * Spiflash
 */

#define AT_QSPIFLASH_TYPE 1

typedef struct pi_spiflash_conf     AT_QSPIFLASH_CONF_T;
typedef struct pi_device            AT_QSPIFLASH_T;
typedef uint32_t                    AT_QSPIFLASH_EXT_ADDR_TYPE;
typedef void *                      AT_QSPIFLASH_LOC_ADDR_TYPE;
typedef pi_cl_ram_req_t             AT_QSPIFLASH_EVENT;

#define AT_QSPIFLASH_EXT2LOC 0
#define AT_QSPIFLASH_LOC2EXT 1

#define AT_QSPIFLASH_CONF_INIT(dev,type,name) \
  pi_spiflash_conf_init(dev)

#define AT_QSPIFLASH_OPEN(dev,conf,err) \
  do { pi_open_from_conf((dev), (conf)); *(err) = pi_flash_open(dev); } while(0)

#define AT_QSPIFLASH_CLOSE(dev) \
  pi_flash_close(dev)

// TODO not yet supported
#define AT_QSPIFLASH_COPY(dev,ext,loc,size,dir,event)

// TODO not yet supported
#define AT_QSPIFLASH_COPY2D(dev,ext,loc,size,stride,len,dir,event)

// TODO not yet supported
#define AT_QSPIFLASH_WAIT(dev,event)


/*
 * OctaSpiflash
 */

#ifdef __GAP9__
#define AT_OSPIFLASH_TYPE 1

#if defined(CONFIG_ATXP032)
typedef struct pi_atxp032_conf      AT_OSPIFLASH_CONF_T;
#else
#if defined(CONFIG_MX25U51245G)
typedef struct pi_mx25u51245g_conf      AT_OSPIFLASH_CONF_T;
#endif
#endif
typedef struct pi_device            AT_OSPIFLASH_T;
typedef uint32_t                    AT_OSPIFLASH_EXT_ADDR_TYPE;
typedef void *                      AT_OSPIFLASH_LOC_ADDR_TYPE;
typedef pi_cl_ram_req_t             AT_OSPIFLASH_EVENT;

#define AT_OSPIFLASH_EXT2LOC 0
#define AT_OSPIFLASH_LOC2EXT 1

#define AT_OSPIFLASH_CONF_INIT(dev,type,name) \
  pi_spiflash_conf_init(dev)

#define AT_OSPIFLASH_OPEN(dev,conf,err) \
  do { pi_open_from_conf((dev), (conf)); *(err) = pi_flash_open(dev); } while(0)

#define AT_OSPIFLASH_CLOSE(dev) \
  pi_flash_close(dev)

// TODO not yet supported
#define AT_OSPIFLASH_COPY(dev,ext,loc,size,dir,event)

// TODO not yet supported
#define AT_OSPIFLASH_COPY2D(dev,ext,loc,size,stride,len,dir,event)

// TODO not yet supported
#define AT_OSPIFLASH_WAIT(dev,event)
#endif


/*
 * SPIflash FS
 */

#define AT_QSPIFLASH_FS_TYPE 1

typedef struct pi_fs_conf AT_QSPIFLASH_FS_CONF_T;

typedef struct
{
  struct pi_device fs;
  struct pi_device qspiflash;
  pi_fs_file_t *file;
} AT_QSPIFLASH_FS_T;

typedef unsigned int AT_QSPIFLASH_FS_EXT_ADDR_TYPE;
typedef void *AT_QSPIFLASH_FS_INT_ADDR_TYPE;
typedef pi_evt_t AT_QSPIFLASH_FS_FC_EVENT;
typedef pi_cl_fs_req_t AT_QSPIFLASH_FS_CL_EVENT;

static inline void __at_qspiflash_fs_open(AT_QSPIFLASH_FS_T *file, int is_write, struct pi_fs_conf *conf, const char *filename, int *err)
{
  struct pi_spiflash_conf qspiflash_conf;
  pi_spiflash_conf_init(&qspiflash_conf);
  pi_open_from_conf(&file->qspiflash, &qspiflash_conf);
  if (pi_flash_open(&file->qspiflash))
  {
    *err = -1;
    return;
  }
  conf->flash = &file->qspiflash;
  if (is_write)
    conf->type = PI_FS_HOST;
  else
    conf->type = PI_FS_READ_ONLY;

  pi_open_from_conf(&file->fs, conf);
  if (pi_fs_mount(&file->fs))
  {
    pi_flash_close(&file->qspiflash);
    *err = -2;
    return;
  }
  if (filename) {
  file->file = pi_fs_open(&file->fs, filename, is_write ? PI_FS_FLAGS_WRITE : 0);
  if (file->file == NULL)
  {
    pi_fs_unmount(&file->fs);
    pi_flash_close(&file->qspiflash);
    *err = -3;
    return;
  }

  if (is_write)
    file->file->size = 4*1024*1024;
  }
  *err = 0;
}

static inline void __at_qspiflash_fs_close(AT_QSPIFLASH_FS_T *file)
{
  pi_fs_close(file->file);
  pi_fs_unmount(&file->fs);
  pi_flash_close(&file->qspiflash);
}

#define AT_QSPIFLASH_FS_EXT2LOC 0
#define AT_QSPIFLASH_FS_LOC2EXT 1

#define AT_QSPIFLASH_FS_CONF_INIT(dev,type,name) \
  pi_fs_conf_init(dev)

#define AT_QSPIFLASH_FS_OPEN(file,conf,filename,err) \
  __at_qspiflash_fs_open(file, 0, conf, filename, err)

#define AT_QSPIFLASH_FS_OPEN_WRITE(file,conf,filename,err) \
  __at_qspiflash_fs_open(file, 1, conf, filename, err)

#define AT_QSPIFLASH_FS_OPEN_SET_SIZE(file, size) \
  file->file->size = size

#define AT_QSPIFLASH_FS_CLOSE(file) \
  __at_qspiflash_fs_close(file)

#define AT_QSPIFLASH_FS_FC_COPY(fs,ext,loc,size,dir,event) \
  pi_fs_copy_async((fs)->file, ext, loc, size, !(dir), pi_evt_sig_init(event))

#define AT_QSPIFLASH_FS_FC_COPY2D(file, dev,ext,loc,size,stride,len,dir,event) \
  pi_fs_copy_2d_async(file->file, ext, loc, size, stride, len, !(dir), pi_evt_sig_init(event))

#define AT_QSPIFLASH_FS_FC_WAIT(file,event) \
  pi_evt_wait(event)

#define AT_QSPIFLASH_FS_CL_COPY(fs,ext,loc,size,dir,event) \
  pi_cl_fs_copy((fs)->file, ext, loc, size, !(dir), event)

#define AT_QSPIFLASH_FS_CL_COPY2D(file, dev,ext,loc,size,stride,len,dir,event) \
  pi_cl_fs_copy_2d(file->file, ext, loc, size, stride, len, !(dir), event)

#define AT_QSPIFLASH_FS_CL_WAIT(file,event) \
  pi_cl_fs_wait(event)


/*
 * OctoSPIflash FS
 */

#ifdef __GAP9__
#define AT_OSPIFLASH_FS_TYPE 1

typedef struct pi_fs_conf AT_OSPIFLASH_FS_CONF_T;

typedef struct
{
  struct pi_device fs;
  struct pi_device ospiflash;
  pi_fs_file_t *file;
} AT_OSPIFLASH_FS_T;

typedef unsigned int AT_OSPIFLASH_FS_EXT_ADDR_TYPE;
typedef void *AT_OSPIFLASH_FS_INT_ADDR_TYPE;
typedef pi_evt_t AT_OSPIFLASH_FS_FC_EVENT;
typedef pi_cl_fs_req_t AT_OSPIFLASH_FS_CL_EVENT;

#if (defined(CONFIG_ATXP032) || defined(CONFIG_MX25U51245G))
static inline void __at_ospiflash_fs_open(AT_OSPIFLASH_FS_T *file, int is_write, struct pi_fs_conf *conf, const char *filename, int *err)
{
  #if defined(CONFIG_ATXP032)
    struct pi_atxp032_conf flash_conf;
    pi_atxp032_conf_init(&flash_conf);
  #else
  #if defined(CONFIG_MX25U51245G)
    struct pi_mx25u51245g_conf flash_conf;
    pi_mx25u51245g_conf_init(&flash_conf);
  #endif
  #endif
  pi_open_from_conf(&file->ospiflash, &flash_conf);
  if (pi_flash_open(&file->ospiflash))
  {
    *err = -1;
    return;
  }
  conf->flash = &file->ospiflash;
  if (is_write)
    conf->type = PI_FS_HOST;
  else
    conf->type = PI_FS_READ_ONLY;

  pi_open_from_conf(&file->fs, conf);
  if (pi_fs_mount(&file->fs))
  {
    pi_flash_close(&file->ospiflash);
    *err = -2;
    return;
  }
  if (filename) {
  file->file = pi_fs_open(&file->fs, filename, is_write ? PI_FS_FLAGS_WRITE : 0);
  if (file->file == NULL)
  {
    pi_fs_unmount(&file->fs);
    pi_flash_close(&file->ospiflash);
    *err = -3;
    return;
  }

  if (is_write)
    file->file->size = 4*1024*1024;
  }
  *err = 0;
}
#endif

static inline void __at_ospiflash_fs_close(AT_OSPIFLASH_FS_T *file)
{
  pi_fs_close(file->file);
  pi_fs_unmount(&file->fs);
  pi_flash_close(&file->ospiflash);
}

#define AT_OSPIFLASH_FS_EXT2LOC 0
#define AT_OSPIFLASH_FS_LOC2EXT 1

#define AT_OSPIFLASH_FS_CONF_INIT(dev,type,name) \
  pi_fs_conf_init(dev)

#define AT_OSPIFLASH_FS_OPEN(file,conf,filename,err) \
  __at_ospiflash_fs_open(file, 0, conf, filename, err)

#define AT_OSPIFLASH_FS_OPEN_WRITE(file,conf,filename,err) \
  __at_ospiflash_fs_open(file, 1, conf, filename, err)

#define AT_OSPIFLASH_FS_OPEN_SET_SIZE(file, size) \
  file->file->size = size

#define AT_OSPIFLASH_FS_CLOSE(file) \
  __at_ospiflash_fs_close(file)

#define AT_OSPIFLASH_FS_FC_COPY(fs,ext,loc,size,dir,event) \
  pi_fs_copy_async((fs)->file, ext, loc, size, !(dir), pi_evt_sig_init(event))

#define AT_OSPIFLASH_FS_FC_COPY2D(file, dev,ext,loc,size,stride,len,dir,event) \
  pi_fs_copy_2d_async(file->file, ext, loc, size, stride, len, !(dir), pi_evt_sig_init(event))

#define AT_OSPIFLASH_FS_FC_WAIT(file,event) \
  pi_evt_wait(event)

#define AT_OSPIFLASH_FS_CL_COPY(fs,ext,loc,size,dir,event) \
  pi_cl_fs_copy((fs)->file, ext, loc, size, !(dir), event)

#define AT_OSPIFLASH_FS_CL_COPY2D(file, dev,ext,loc,size,stride,len,dir,event) \
  pi_cl_fs_copy_2d(file->file, ext, loc, size, stride, len, !(dir), event)

#define AT_OSPIFLASH_FS_CL_WAIT(file,event) \
  pi_cl_fs_wait(event)
#endif

#ifdef __GAP9__

/*
 * EMRAM
 */

#define AT_EMRAMFLASH_TYPE 1

typedef struct pi_mram_conf         AT_EMRAMFLASH_CONF_T;
typedef struct pi_device            AT_EMRAMFLASH_T;
typedef uint32_t                    AT_EMRAMFLASH_EXT_ADDR_TYPE;
typedef void *                      AT_EMRAMFLASH_LOC_ADDR_TYPE;
typedef pi_cl_ram_req_t             AT_EMRAMFLASH_EVENT;

#define AT_EMRAMFLASH_EXT2LOC 0
#define AT_EMRAMFLASH_LOC2EXT 1

#define AT_EMRAMFLASH_CONF_INIT(dev,type,name) \
  pi_mram_conf_init(dev)

#define AT_EMRAMFLASH_OPEN(dev,conf,err) \
  do { pi_open_from_conf((dev), (conf)); *(err) = pi_flash_open(dev); } while(0)

#define AT_EMRAMFLASH_CLOSE(dev) \
  pi_flash_close(dev)

// TODO not yet supported
#define AT_EMRAMFLASH_COPY(dev,ext,loc,size,dir,event)

// TODO not yet supported
#define AT_EMRAMFLASH_COPY2D(dev,ext,loc,size,stride,len,dir,event)

// TODO not yet supported
#define AT_EMRAMFLASH_WAIT(dev,event)


/*
 * EMRAM FS
 */

#define AT_EMRAMFLASH_FS_TYPE 1

typedef struct pi_fs_conf AT_EMRAMFLASH_FS_CONF_T;

typedef struct
{
  struct pi_device fs;
  struct pi_device emramflash;
  pi_fs_file_t *file;
} AT_EMRAMFLASH_FS_T;

typedef unsigned int AT_EMRAMFLASH_FS_EXT_ADDR_TYPE;
typedef void *AT_EMRAMFLASH_FS_INT_ADDR_TYPE;
typedef pi_evt_t AT_EMRAMFLASH_FS_FC_EVENT;
typedef pi_cl_fs_req_t AT_EMRAMFLASH_FS_CL_EVENT;

static inline void __at_emramflash_fs_open(AT_EMRAMFLASH_FS_T *file, int is_write, struct pi_fs_conf *conf, const char *filename, int *err)
{
  struct pi_mram_conf emramflash_conf;
  pi_mram_conf_init(&emramflash_conf);
  if (pi_pmu_voltage_get(PI_PMU_VOLTAGE_DOMAIN_CHIP) == 800) emramflash_conf.baudrate = 37000000;
  else emramflash_conf.baudrate = 34000000;
  pi_open_from_conf(&file->emramflash, &emramflash_conf);
  if (pi_flash_open(&file->emramflash))
  {
    *err = -1;
    return;
  }
  conf->flash = &file->emramflash;
  if (is_write)
    conf->type = PI_FS_HOST;
  else
    conf->type = PI_FS_READ_ONLY;

  pi_open_from_conf(&file->fs, conf);
  if (pi_fs_mount(&file->fs))
  {
    pi_flash_close(&file->emramflash);
    *err = -2;
    return;
  }
  if (filename) {
    file->file = pi_fs_open(&file->fs, filename, is_write ? PI_FS_FLAGS_WRITE : 0);
    if (file->file == NULL)
    {
      pi_fs_unmount(&file->fs);
      pi_flash_close(&file->emramflash);
      *err = -3;
      return;
    }

  if (is_write)
    file->file->size = 3*512*1024;
  }
  *err = 0;
}

static inline void __at_emramflash_fs_close(AT_EMRAMFLASH_FS_T *file)
{
  pi_fs_close(file->file);
  pi_fs_unmount(&file->fs);
  pi_flash_close(&file->emramflash);
}

#define AT_EMRAMFLASH_FS_EXT2LOC 0
#define AT_EMRAMFLASH_FS_LOC2EXT 1

#define AT_EMRAMFLASH_FS_CONF_INIT(dev,type,name) \
  pi_fs_conf_init(dev)

#define AT_EMRAMFLASH_FS_OPEN(file,conf,filename,err) \
  __at_emramflash_fs_open(file, 0, conf, filename, err)

#define AT_EMRAMFLASH_FS_OPEN_WRITE(file,conf,filename,err) \
  __at_emramflash_fs_open(file, 1, conf, filename, err)

#define AT_EMRAMFLASH_FS_OPEN_SET_SIZE(file, size) \
  file->file->size = size

#define AT_EMRAMFLASH_FS_CLOSE(file) \
  __at_emramflash_fs_close(file)

#define AT_EMRAMFLASH_FS_FC_COPY(fs,ext,loc,size,dir,event) \
  pi_fs_copy_async((fs)->file, ext, loc, size, !(dir), pi_evt_sig_init(event))

#define AT_EMRAMFLASH_FS_FC_COPY2D(file, dev,ext,loc,size,stride,len,dir,event) \
  pi_fs_copy_2d_async(file->file, ext, loc, size, stride, len, !(dir), pi_evt_sig_init(event))

#define AT_EMRAMFLASH_FS_FC_WAIT(file,event) \
  pi_evt_wait(event)

#define AT_EMRAMFLASH_FS_CL_COPY(fs,ext,loc,size,dir,event) \
  pi_cl_fs_copy((fs)->file, ext, loc, size, !(dir), event)

#define AT_EMRAMFLASH_FS_CL_COPY2D(file, dev,ext,loc,size,stride,len,dir,event) \
  pi_cl_fs_copy_2d(file->file, ext, loc, size, stride, len, !(dir), event)

#define AT_EMRAMFLASH_FS_CL_WAIT(file,event) \
  pi_cl_fs_wait(event)

#endif

/*
 * DMA
 */

typedef pi_cl_dma_cmd_t AT_L2_EVENT;
typedef uint32_t AT_L2_EXT_ADDR_TYPE;
typedef uint32_t AT_L2_LOC_ADDR_TYPE;

typedef char *AT_L2_POINTER;
typedef char *AT_L1_POINTER;
typedef char *AT_L2_INT_ADDR_TYPE;

#define AT_L2_EXT2LOC 0
#define AT_L2_LOC2EXT 1

#define AT_L2_COPY(dev,ext,loc,size,dir,event) pi_cl_dma_cmd((AT_L2_EXT_ADDR_TYPE)(ext), (AT_L2_LOC_ADDR_TYPE)(loc), (size), !(dir), (event));

#define AT_L2_COPY_MERGED(dev,ext,loc,size,dir,event) pi_cl_dma_cmd_merged((AT_L2_EXT_ADDR_TYPE)(ext), (AT_L2_LOC_ADDR_TYPE)(loc), (size), !(dir), (event));

#define AT_L2_COPY2D(dev,ext,loc,size,stride,length,dir,event) pi_cl_dma_cmd_2d((AT_L2_EXT_ADDR_TYPE)(ext), (AT_L2_LOC_ADDR_TYPE)(loc), (size), (stride), (length), !(dir), (event));

#define AT_L2_COPY2D_MERGED(dev,ext,loc,size,stride,length,dir,event) pi_cl_dma_cmd_2d((AT_L2_EXT_ADDR_TYPE)(ext), (AT_L2_LOC_ADDR_TYPE)(loc), (size), (stride), (length), !(dir), (event));

#define AT_L2_WAIT(dev,event) pi_cl_dma_cmd_wait(event);



/*
 * Team
 */

typedef void (*AT_FORK_FUN_TYPE)(void *);
typedef void *AT_FORK_ARG_TYPE;

#define AT_FORK(nb_cores,entry,arg) pi_cl_team_fork((nb_cores),(AT_FORK_FUN_TYPE)(entry),(AT_FORK_ARG_TYPE)(arg))
#define AT_FORK_CC(nb_cores,entry,arg) pi_cl_team_fork_cc((nb_cores),(AT_FORK_FUN_TYPE)(entry),(AT_FORK_ARG_TYPE)(arg))
#define AT_FORK_WAIT()              pi_cl_team_barrier()


#define AT_FORK_ASYNC(nb_cores,entry,arg) pi_team_offload((nb_cores),(AT_FORK_FUN_TYPE)(entry),(AT_FORK_ARG_TYPE)(arg))
#define AT_FORK_ASYNC_WAIT()              pi_team_offload_wait()
#define AT_YIELD()			  pi_cl_task_yield()

#define AT_DELEGATE_FC_WRAPPER(__func, __arg_t)                             \
typedef struct {                                                            \
  __arg_t *arg;                                                             \
  unsigned char done;                                                       \
  unsigned char cid;                                                        \
  pi_callback_t callback;                                                   \
} at_fc_req_ ## __func ## _t;                                               \
                                                                            \
__attribute__ ((noinline)) void __ ## __func ## _fc_req(void *_req) {       \
  at_fc_req_ ## __func ## _t * req = (at_fc_req_ ## __func ## _t *)_req;    \
  __func(req->arg);                                                         \
  cl_notify_task_done(&(req->done), req->cid);                              \
}

#define AT_DELEGATE_FC(__func, __arg)                                       \
{                                                                           \
  at_fc_req_ ## __func ## _t req;                                           \
  req.arg = __arg;                                                          \
  req.cid = pi_cluster_id();                                                \
  req.done = 0;                                                             \
  pi_callback_init(&(req.callback), __ ## __func ## _fc_req, (void *) &req);\
  pi_cl_send_callback_to_fc(&(req.callback));                               \
  cl_wait_task(&(req.done));                                                \
} while(0)

#if defined (__GAP9__) && defined (__FREERTOS__)

typedef unsigned int AT_COMPRESSOR_EXT_ADDR_TYPE;
typedef unsigned int AT_COMPRESSOR_INT_ADDR_TYPE;
typedef pi_cl_dma_decompressor_cmd_t AT_COMPRESSOR_EVENT_TYPE;

#define AT_INIT_COMPRESS(__event) pi_cl_dma_decompressor_init()

#define AT_COMPRESS_CMD(__lut, __lut_size, __lut_bits, __val_len, __is_sparse, __sparse_val) \
{ \
	.loc            = 0,\
	.ext            = 0,\
  .conf = { \
    .decompr_mode = ((__is_sparse)?PI_CL_DMA_DECOMPRESSOR_MODE_T3:PI_CL_DMA_DECOMPRESSOR_MODE_T2), \
    .extension_type = (((__val_len)==1)?PI_CL_DMA_DECOMPRESSOR_EXT_TYPE_8:PI_CL_DMA_DECOMPRESSOR_EXT_TYPE_16), \
    .item_bit_width = (__lut_bits), \
    .sign_extension = PI_CL_DMA_DECOMPRESSOR_EXT_SIGN_UNSIGNED, \
    .start_bit = 0, \
    .decompr_direction = PI_CL_DMA_DECOMPRESSOR_DIR_EXT2LOC, \
    .start_byte = 0, \
    .items_to_transfer = 0 \
    }, \
    .transf_type = PI_CL_DMA_DECOMPRESSOR_TRANSF_EXT_LIN_LOC_LIN, \
    .l2_2d = { .count = 0, .stride = 0 }, \
    .tcdm_2d = { .count = 0, .stride = 0 }, \
    .lut = (__lut), \
    .lut_size = (__lut_size), \
    .done = 0, \
    .next_cmd = 0, \
    .flag = { .all = 0 } \
}

#define AT_SET_COMPRESSOR_UPDATE(__event) \
do { \
  (__event)->flag.update_lut = 1; \
} while (0)

#define AT_COMPRESSOR_COPY(__file, __ext, __loc, __size, __dir, __event) \
  do { \
    (__event)->ext = (__ext); \
    (__event)->loc = (__loc); \
    (__event)->conf.items_to_transfer = (__size);                  \
    pi_cl_dma_decompressor_cmd(__event, (__ext), (__loc), (__event)->conf, (__event)->transf_type, (__event)->lut_size); \
  } while (0)

#define AT_COMPRESSOR_WAIT(file,event) pi_cl_dma_decompressor_wait(event)

#endif

#endif
