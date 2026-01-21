#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <cstdint>

struct PixelData
{
    float Latitude;   ///< Geographic latitude of the pixel
    float Longitude;  ///< Geographic longitude of the pixel
    float Altitude;   ///< Elevation above sea level
    float Slope;      ///< Terrain steepness at the pixel
    float Aspect;     ///< Direction of terrain slope
    float DistanceToOcean;
    float WindDirectionX;
    float WindDirectionY;
    uint8_t IsWindOnshore;
    uint8_t CellType; // 0 = Land, 1 = Ocean, etc.
};

void ReadBinaryFile(const std::string& FilePath)
{
    std::ifstream InFile(FilePath, std::ios::binary);
    if (!InFile.is_open())
    {
        std::cerr << "Failed to open binary file: " << FilePath << std::endl;
        return;
    }

    // Read the number of pixels
    int32_t NumPixels;
    InFile.read(reinterpret_cast<char*>(&NumPixels), sizeof(int32_t));
    std::cout << "Number of Pixels: " << NumPixels << std::endl;

    // Read first few pixel entries
    int ReadCount = std::min(NumPixels, 10); // Read only the first 10 entries for testing
    std::vector<PixelData> Data(ReadCount);
    InFile.read(reinterpret_cast<char*>(Data.data()), ReadCount * sizeof(PixelData));

    // Display data in readable format
    std::cout << std::fixed << std::setprecision(4);
    for (int i = 0; i < ReadCount; ++i)
    {
        std::cout << "Pixel " << i << ": "
                  << "Lat=" << Data[i].Latitude
                  << ", Lon=" << Data[i].Longitude
                  << ", Alt=" << Data[i].Altitude
                  << ", Slope=" << Data[i].Slope
                  << ", Aspect=" << Data[i].Aspect
                  << ", DistToOcean=" << Data[i].DistanceToOcean
                  << ", WindX=" << Data[i].WindDirectionX
                  << ", WindY=" << Data[i].WindDirectionY
                  << ", IsWindOnshore=" << static_cast<int>(Data[i].IsWindOnshore)
                  << std::endl;
    }

    InFile.close();
}

int main()
{
    std::string FilePath = "C:/Users/markb/Documents/Unreal Projects/Biomes/HeightmapData.bin"; // Adjust path if needed
    ReadBinaryFile(FilePath);
    return 0;
}
