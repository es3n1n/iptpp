#pragma once
#include <iptpp/error.hpp>

#include <intel-pt.h>

#include <expected>
#include <utility>

namespace iptpp {
    class Image {
    public:
        Image(const Image&) = delete;
        Image& operator=(const Image&) = delete;

        Image(Image&& other) noexcept: image_(std::exchange(other.image_, nullptr)) { }

        Image& operator=(Image&& other) noexcept {
            if (this != &other) {
                if (image_) {
                    pt_image_free(image_);
                }
                image_ = std::exchange(other.image_, nullptr);
            }
            return *this;
        }

        ~Image() {
            if (image_) {
                pt_image_free(image_);
            }
        }

        [[nodiscard]] static std::expected<Image, ErrorCode> create(const char* name = nullptr) {
            auto* img = pt_image_alloc(name);
            if (!img) {
                return std::unexpected(ErrorCode::NO_MEM);
            }
            return Image(img);
        }

        int set_callback(read_memory_callback_t* callback, void* context) {
            return pt_image_set_callback(image_, callback, context);
        }

        template <typename F>
        void set_read_callback(F* callable) {
            pt_image_set_callback(
                image_,
                [](uint8_t* buf, size_t size, const pt_asid* asid, uint64_t ip, void* ctx) -> int {
                    //
                    return (*static_cast<F*>(ctx))(buf, size, asid, ip);
                },
                static_cast<void*>(callable));
        }

        [[nodiscard]] pt_image* get() const {
            return image_;
        }

    private:
        explicit Image(pt_image* image): image_(image) { }
        pt_image* image_ = nullptr;
    };
} // namespace iptpp
