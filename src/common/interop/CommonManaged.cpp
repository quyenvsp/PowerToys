#include "pch.h"
#include "CommonManaged.h"
#include "CommonManaged.g.cpp"
#include <common/version/version.h>
#include "../../modules/videoconference/VideoConferenceShared/MicrophoneDevice.h"
#include "../../modules/videoconference/VideoConferenceShared/VideoCaptureDeviceList.h"

namespace winrt::PowerToys::Interop::implementation
{
    hstring CommonManaged::GetProductVersion()
    {
        return hstring{ get_product_version() };
    }

    hstring CommonManaged::GetProductVersionChannel()
    {
        return hstring{ get_product_version_channel() };
    }

    hstring CommonManaged::GetProductVersionSourceCommit()
    {
        return hstring{ get_product_version_source_commit() };
    }

    winrt::Windows::Foundation::Collections::IVector<hstring> CommonManaged::GetAllActiveMicrophoneDeviceNames()
    {
        std::vector<hstring> names;
        for (const auto& device : MicrophoneDevice::getAllActive())
        {
            names.push_back(hstring{ device->name().data() });
        }
        return winrt::multi_threaded_vector(std::move(names));
    }

    winrt::Windows::Foundation::Collections::IVector<hstring> CommonManaged::GetAllVideoCaptureDeviceNames()
    {
        std::vector<hstring> names;
        VideoCaptureDeviceList devices;
        devices.EnumerateDevices();
        for (UINT32 i = 0; i < devices.Count(); ++i)
        {
            hstring name = devices.GetDeviceName(i).data();
            if (name != L"PowerToys VideoConference Mute")
            {
                names.push_back(std::move(name));
            }
        }
        return winrt::multi_threaded_vector(std::move(names));
    }
}
