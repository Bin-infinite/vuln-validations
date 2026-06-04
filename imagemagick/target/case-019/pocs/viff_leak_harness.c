#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "MagickCore/MagickCore.h"

static size_t fail_size;
static int fail_enabled;
static int fail_count;

static void *faulting_acquire(size_t size)
{
  if ((fail_enabled != 0) && (size == fail_size))
    {
      fail_count++;
      errno=ENOMEM;
      fprintf(stderr,"faulting_acquire: returning NULL for %zu bytes\n",size);
      return NULL;
    }
  return malloc(size);
}

static void *faulting_resize(void *ptr,size_t size)
{
  if ((fail_enabled != 0) && (size == fail_size))
    {
      fail_count++;
      errno=ENOMEM;
      fprintf(stderr,"faulting_resize: returning NULL for %zu bytes\n",size);
      return NULL;
    }
  return realloc(ptr,size);
}

static void faulting_destroy(void *ptr)
{
  free(ptr);
}

int main(int argc,char **argv)
{
  ExceptionInfo
    *exception;

  Image
    *image;

  ImageInfo
    *read_info,
    *write_info;

  MagickBooleanType
    status;

  if (argc != 3)
    {
      fprintf(stderr,"usage: %s input-palette.png output.viff\n",argv[0]);
      return 2;
    }

  MagickCoreGenesis(*argv,MagickFalse);
  exception=AcquireExceptionInfo();
  read_info=AcquireImageInfo();
  (void) CopyMagickString(read_info->filename,argv[1],MagickPathExtent);
  (void) CopyMagickString(read_info->magick,"PNG",MagickPathExtent);
  image=ReadImage(read_info,exception);
  if (image == NULL)
    {
      CatchException(exception);
      return 3;
    }
  if ((image->storage_class != PseudoClass) || (image->colors < 3))
    {
      fprintf(stderr,"unexpected input class/colors: class=%d colors=%zu\n",
        (int) image->storage_class,image->colors);
      image=DestroyImage(image);
      return 4;
    }

  write_info=CloneImageInfo(read_info);
  (void) CopyMagickString(write_info->filename,argv[2],MagickPathExtent);
  (void) CopyMagickString(write_info->magick,"VIFF",MagickPathExtent);
  (void) CopyMagickString(image->filename,argv[2],MagickPathExtent);

  fail_size=3*image->colors;
  SetMagickMemoryMethods(faulting_acquire,faulting_resize,faulting_destroy);
  fail_enabled=1;
  status=WriteImage(write_info,image,exception);
  fail_enabled=0;

  fprintf(stderr,"WriteImage status=%d fail_size=%zu fail_count=%d\n",
    (int) status,fail_size,fail_count);
  if (status == MagickFalse)
    CatchException(exception);

  image=DestroyImage(image);
  write_info=DestroyImageInfo(write_info);
  read_info=DestroyImageInfo(read_info);
  exception=DestroyExceptionInfo(exception);
  MagickCoreTerminus();
  return fail_count == 0 ? 5 : 0;
}
