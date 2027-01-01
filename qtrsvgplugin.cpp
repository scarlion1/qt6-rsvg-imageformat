#include <librsvg/rsvg.h>

#include <QImageIOPlugin>
#include <QImageIOHandler>
#include <QImage>
#include <QSize>
#include <QVariant>
#include <QtMath>

class RsvgHandler : public QImageIOHandler {
public:
    ~RsvgHandler() override {
        if (m_handle) g_object_unref(m_handle);
    }

    bool canRead() const override {
        if (!device()) return false;
        QByteArray header = device()->peek(512);
        return header.contains("<svg") || header.startsWith("\x1f\x8b");
    }

    bool supportsOption(ImageOption option) const override {
        return option == Size || option == ScaledSize;
    }

    QVariant option(ImageOption option) const override {
        if (option == ScaledSize) {
            return m_scaledSize;
        }
        if (option == Size) {
            if (!ensureLoaded()) return {};
            return defaultSize();
        }
        return {};
    }

    void setOption(ImageOption option, const QVariant &value) override {
        if (option == ScaledSize) {
            m_scaledSize = value.toSize();
        }
    }

    bool read(QImage *image) override {
        if (!ensureLoaded()) return false;

        QSize target = m_scaledSize.isValid() && !m_scaledSize.isEmpty()
                           ? m_scaledSize
                           : defaultSize();

        int w = qMax(1, target.width());
        int h = qMax(1, target.height());

        QImage out(w, h, QImage::Format_ARGB32_Premultiplied);
        out.fill(Qt::transparent);

        cairo_surface_t *surface = cairo_image_surface_create_for_data(
            out.bits(), CAIRO_FORMAT_ARGB32, w, h, out.bytesPerLine());
        cairo_t *cr = cairo_create(surface);

        RsvgRectangle viewport = { 0.0, 0.0, static_cast<double>(w), static_cast<double>(h) };
        GError *error = nullptr;
        bool ok = rsvg_handle_render_document(m_handle, cr, &viewport, &error);

        cairo_destroy(cr);
        cairo_surface_destroy(surface);
        if (error) g_error_free(error);

        if (!ok) return false;
        *image = out;
        return true;
    }

private:
    bool ensureLoaded() const {
        if (m_handle) return true;
        if (!device()) return false;

        QByteArray data = device()->readAll();
        GError *error = nullptr;
        m_handle = rsvg_handle_new_from_data(
            reinterpret_cast<const guint8 *>(data.constData()), data.size(), &error);
        if (error) g_error_free(error);
        return m_handle != nullptr;
    }

    QSize defaultSize() const {
        gdouble width = 0, height = 0;
        if (rsvg_handle_get_intrinsic_size_in_pixels(m_handle, &width, &height) && width > 0 && height > 0) {
            return QSize(qCeil(width), qCeil(height));
        }

        gboolean has_vb = FALSE;
        RsvgRectangle vb;
        rsvg_handle_get_intrinsic_dimensions(m_handle, nullptr, nullptr, nullptr, nullptr, &has_vb, &vb);
        if (has_vb && vb.width > 0 && vb.height > 0) {
            return QSize(qCeil(vb.width), qCeil(vb.height));
        }

        return QSize(512, 512);
    }

    mutable RsvgHandle *m_handle = nullptr;
    QSize m_scaledSize;
};

class RsvgPlugin : public QImageIOPlugin {
    Q_OBJECT
    Q_PLUGIN_METADATA(IID "org.qt-project.Qt.QImageIOHandlerFactoryInterface" FILE "rsvg.json")

public:
    Capabilities capabilities(QIODevice *device, const QByteArray &format) const override {
        if (format == "svg" || format == "svgz") return CanRead;
        if (!format.isEmpty() || !device || !device->isOpen()) return {};
        QByteArray header = device->peek(512);
        if (header.contains("<svg") || header.startsWith("\x1f\x8b")) return CanRead;
        return {};
    }

    QImageIOHandler *create(QIODevice *device, const QByteArray &format) const override {
        auto *handler = new RsvgHandler();
        handler->setDevice(device);
        handler->setFormat(format);
        return handler;
    }
};

#include "qtrsvgplugin.moc"
