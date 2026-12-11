/*=========================================================================
 *
 *  Copyright NumFOCUS
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *         https://www.apache.org/licenses/LICENSE-2.0.txt
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 *
 *=========================================================================*/

#ifndef TileImage_h
#define TileImage_h

#include "itkTileImageFilter.h"

// Replicates the image tileFactor times along each axis.
template <typename TImageType>
itk::SmartPointer<TImageType>
TileImage(itk::SmartPointer<TImageType> image, unsigned int tileFactor)
{
  if (tileFactor <= 1)
  {
    return image;
  }
  using TileFilterType = itk::TileImageFilter<TImageType, TImageType>;
  auto                                     tiler = TileFilterType::New();
  typename TileFilterType::LayoutArrayType layout;
  layout.Fill(tileFactor);
  tiler->SetLayout(layout);
  unsigned int numberOfTiles = 1;
  for (unsigned int d = 0; d < TImageType::ImageDimension; ++d)
  {
    numberOfTiles *= tileFactor;
  }
  for (unsigned int i = 0; i < numberOfTiles; ++i)
  {
    tiler->SetInput(i, image);
  }
  tiler->Update();
  itk::SmartPointer<TImageType> tiled = tiler->GetOutput();
  tiled->DisconnectPipeline();
  return tiled;
}

#endif
