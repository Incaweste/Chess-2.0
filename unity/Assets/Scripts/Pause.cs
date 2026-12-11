using UnityEngine;

public class Pause : MonoBehaviour
{
    private void Awake()
    {
        SetActive(false);
    }
    public void SetActive(bool isActive)
    {
        gameObject.SetActive(isActive);
    }

    public void OnAgree()
    {
#if UNITY_EDITOR
        UnityEditor.EditorApplication.ExitPlaymode();
#else
        Application.Quit(0);
#endif
    }

    public void OnDisagree()
    {
        SetActive(false);
    }
}
