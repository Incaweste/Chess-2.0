using System;
using UnityEngine;

public class Cell : MonoBehaviour
{
    private const int MarkSortingOrder = 1;
    private const int MarkTextureSize = 128;

    private static readonly Color MarkColor = new Color(0f, 0f, 0f, 0.3f);
    private static readonly Color CheckColor = new Color(1f, 0.1f, 0.1f, 0.95f);
    private static Sprite dotSprite;
    private static Sprite ringSprite;
    private static Sprite glowSprite;

    private SpriteRenderer markRenderer;
    private SpriteRenderer checkRenderer;

    public Vector2Int Coordinates { get; private set; }

    public string Notation { get; private set; }

    public ChessPiece Piece { get; set; }

    public bool IsEmpty => Piece == null;

    public void Init(Vector2Int coordinates, string notation)
    {
        Coordinates = coordinates;
        Notation = notation;
        name = $"Cell {notation}";
    }

    public void SetMark(bool isMarked, bool isCapture = false)
    {
        if (markRenderer == null)
        {
            if (!isMarked)
                return;

            markRenderer = CreateMarkRenderer("Mark", MarkColor);
        }

        markRenderer.sprite = isCapture ? GetRingSprite() : GetDotSprite();
        markRenderer.enabled = isMarked;
    }

    public void SetCheck(bool isCheck)
    {
        if (checkRenderer == null)
        {
            if (!isCheck)
                return;

            checkRenderer = CreateMarkRenderer("Check", CheckColor);
            checkRenderer.sprite = GetGlowSprite();
        }

        checkRenderer.enabled = isCheck;
    }

    private SpriteRenderer CreateMarkRenderer(string objectName, Color color)
    {
        var markObject = new GameObject(objectName);
        markObject.transform.SetParent(transform, false);

        var renderer = markObject.AddComponent<SpriteRenderer>();
        renderer.color = color;
        renderer.sortingOrder = MarkSortingOrder;
        return renderer;
    }

    private static Sprite GetGlowSprite()
    {
        if (glowSprite == null)
            glowSprite = BuildSprite(distance => Mathf.Clamp01(1f - distance / 0.5f));

        return glowSprite;
    }

    private static Sprite GetDotSprite()
    {
        if (dotSprite == null)
            dotSprite = CreateRingSprite(-1f, 0.17f);

        return dotSprite;
    }

    private static Sprite GetRingSprite()
    {
        if (ringSprite == null)
            ringSprite = CreateRingSprite(0.42f, 0.48f);

        return ringSprite;
    }

    private static Sprite CreateRingSprite(float innerRadius, float outerRadius)
    {
        return BuildSprite(distance =>
        {
            float outer = Mathf.Clamp01((outerRadius - distance) * MarkTextureSize + 0.5f);
            float inner = Mathf.Clamp01((distance - innerRadius) * MarkTextureSize + 0.5f);
            return outer * inner;
        });
    }

    private static Sprite BuildSprite(Func<float, float> alphaAtDistance)
    {
        int size = MarkTextureSize;
        var texture = new Texture2D(size, size, TextureFormat.RGBA32, false)
        {
            filterMode = FilterMode.Bilinear,
            wrapMode = TextureWrapMode.Clamp
        };

        var pixels = new Color[size * size];
        var center = new Vector2((size - 1) / 2f, (size - 1) / 2f);

        for (int y = 0; y < size; ++y)
        {
            for (int x = 0; x < size; ++x)
            {
                float distance = Vector2.Distance(new Vector2(x, y), center) / size;

                pixels[y * size + x] = new Color(1f, 1f, 1f, alphaAtDistance(distance));
            }
        }

        texture.SetPixels(pixels);
        texture.Apply();

        return Sprite.Create(texture, new Rect(0, 0, size, size), new Vector2(0.5f, 0.5f), size);
    }
}