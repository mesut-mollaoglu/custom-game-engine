#include "window.hpp"

static constexpr int32_t g_kDefaultTabSpace = 18;
static constexpr int32_t g_kDefaultVerticalTabSpace = 23;
static constexpr int32_t g_kMaxGeoBatchVertices = 512;
static constexpr int32_t g_kMaxGeoBatchIndices = 256;
static constexpr int32_t g_kNumCharacters = 95;
static constexpr int32_t g_kDefaultTextureSlot = 0;

void Framebuffer::Build(const std::vector<GLenum>& attachments)
{
    glGenFramebuffers(1, &id);
    glGenRenderbuffers(1, &rbo);
    glBindFramebuffer(GL_FRAMEBUFFER, id);
    glBindRenderbuffer(GL_RENDERBUFFER, rbo);
    int maxColorAttachments = 0;
    glGetIntegerv(GL_MAX_COLOR_ATTACHMENTS, &maxColorAttachments);
    const std::size_t size = attachments.size();
    renderTargets.resize(size);
    for(std::size_t i = 0; i < size; i++)
    {
        if((std::int32_t)attachments[i] >= GL_COLOR_ATTACHMENT0 && (std::int32_t)attachments[i] <= GL_COLOR_ATTACHMENT0 + maxColorAttachments)
            CreateTexture(renderTargets[i], width, height);
        else if(attachments[i] == GL_DEPTH_STENCIL_ATTACHMENT)
            CreateTexture(renderTargets[i], width, height, GL_DEPTH24_STENCIL8, GL_UNSIGNED_INT_24_8);
        else if(attachments[i] == GL_DEPTH_ATTACHMENT)
            CreateTexture(renderTargets[i], width, height, GL_DEPTH_COMPONENT, GL_UNSIGNED_INT);
        else if(attachments[i] == GL_STENCIL_ATTACHMENT)
            CreateTexture(renderTargets[i], width, height, GL_STENCIL_INDEX, GL_UNSIGNED_BYTE);
        glFramebufferTexture2D(GL_FRAMEBUFFER, attachments[i], GL_TEXTURE_2D, renderTargets[i], 0);
    }
    glDrawBuffers(size, attachments.data());
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, width, height);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, rbo);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glBindRenderbuffer(GL_RENDERBUFFER, 0);
}