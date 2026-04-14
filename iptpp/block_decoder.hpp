#pragma once
#include <iptpp/config.hpp>
#include <iptpp/error.hpp>
#include <iptpp/image.hpp>

#include <intel-pt.h>

#include <cstdint>
#include <cstdio>
#include <expected>
#include <span>
#include <utility>

namespace iptpp {
    class BlockDecoder {
    public:
        BlockDecoder(const BlockDecoder&) = delete;
        BlockDecoder& operator=(const BlockDecoder&) = delete;

        BlockDecoder(BlockDecoder&& other) noexcept: decoder_(std::exchange(other.decoder_, nullptr)) { }

        BlockDecoder& operator=(BlockDecoder&& other) noexcept {
            if (this != &other) {
                if (decoder_) {
                    pt_blk_free_decoder(decoder_);
                }
                decoder_ = std::exchange(other.decoder_, nullptr);
            }
            return *this;
        }

        ~BlockDecoder() {
            if (decoder_) {
                pt_blk_free_decoder(decoder_);
            }
        }

        [[nodiscard]] static std::expected<BlockDecoder, ErrorCode> create(const pt_config& config) {
            auto* dec = pt_blk_alloc_decoder(&config);
            if (!dec) {
                return std::unexpected(ErrorCode::NO_MEM);
            }
            return BlockDecoder(dec);
        }

        [[nodiscard]] static std::expected<BlockDecoder, ErrorCode> create(const std::span<const std::uint8_t> trace) {
            const auto config = make_config(trace);
            return create(config);
        }

        int set_image(const Image& image) {
            return pt_blk_set_image(decoder_, image.get());
        }

        [[nodiscard]] int sync_forward() {
            return pt_blk_sync_forward(decoder_);
        }

        [[nodiscard]] int next(pt_block& block) {
            return pt_blk_next(decoder_, &block, sizeof(block));
        }

        [[nodiscard]] int event(pt_event& ev) {
            return pt_blk_event(decoder_, &ev, sizeof(ev));
        }

        [[nodiscard]] int get_offset(std::uint64_t& offset) const {
            return pt_blk_get_offset(decoder_, &offset);
        }

        struct DecodeResult {
            std::uint64_t errors = 0;
            std::uint64_t nomap = 0;
            std::uint64_t bad_opc = 0;
            std::uint64_t bad_packet = 0;
            std::uint64_t nosync = 0;
            std::uint64_t overflow = 0;
            std::uint64_t bad_retcomp = 0;
            std::uint64_t other = 0;

            void record(const int status) {
                errors++;
                switch (-status) {
                case pte_nomap:
                    nomap++;
                    break;
                case pte_bad_opc:
                    bad_opc++;
                    break;
                case pte_bad_packet:
                    bad_packet++;
                    break;
                case pte_nosync:
                    nosync++;
                    break;
                case pte_overflow:
                    overflow++;
                    break;
                case pte_bad_retcomp:
                    bad_retcomp++;
                    break;
                default:
                    std::fprintf(stderr, "[iptpp] unknown decode error: %s (%d)\n", pt_errstr(pt_errcode(status)), -status);
                    other++;
                    break;
                }
            }
        };

        template <typename F>
        DecodeResult for_each_block(F&& fn) {
            DecodeResult result;
            std::uint64_t sync_offset = 0;

            for (;;) {
                int s = pt_blk_sync_forward(decoder_);
                if (s < 0) {
                    if (s == -pte_eos) {
                        break;
                    }

                    std::uint64_t new_offset = 0;
                    pt_blk_get_offset(decoder_, &new_offset);
                    if (new_offset <= sync_offset) {
                        break;
                    }

                    sync_offset = new_offset;
                    continue;
                }

                bool stop = false;
                for (;;) {
                    while (s & pts_event_pending) {
                        pt_event ev = {};
                        s = pt_blk_event(decoder_, &ev, sizeof(ev));
                        if (s < 0) {
                            break;
                        }
                    }

                    if (s < 0 || (s & pts_eos)) {
                        break;
                    }

                    pt_block block = {};
                    s = pt_blk_next(decoder_, &block, sizeof(block));
                    if (block.ninsn > 0 && !fn(block)) {
                        stop = true;
                        break;
                    }

                    if (s < 0) {
                        if (s == -pte_eos) {
                            break;
                        }

                        result.record(s);
                        break;
                    }
                }

                if (stop || s == -pte_eos) {
                    break;
                }
            }

            return result;
        }

        [[nodiscard]] pt_block_decoder* get() const {
            return decoder_;
        }

    private:
        explicit BlockDecoder(pt_block_decoder* decoder): decoder_(decoder) { }
        pt_block_decoder* decoder_ = nullptr;
    };
} // namespace iptpp
