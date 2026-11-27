"""Estimate relative gyro axes from paired, sufficiently excited samples.

This does not estimate sensor positions, lidar point axes or clock offset.
"""
import numpy as np

BODY_RAW_TO_FLU = np.array([[0., -1., 0.], [-1., 0., 0.], [0., 0., -1.]])

def estimate_relative_gyro_rotation(body_raw, lidar_raw, min_axis_std=0.03):
    b = np.asarray(body_raw, dtype=float)
    l = np.asarray(lidar_raw, dtype=float)
    if b.ndim != 2 or b.shape != l.shape or b.shape[1] != 3 or len(b) < 100:
        return {'status':'insufficient_samples'}
    if not (np.isfinite(b).all() and np.isfinite(l).all()):
        return {'status':'invalid_samples'}
    b = b @ BODY_RAW_TO_FLU.T
    b -= b.mean(axis=0); l = l - l.mean(axis=0)
    # All three axes must vary to distinguish a complete 3D rotation.
    bstd=np.linalg.svd(b,compute_uv=False)/np.sqrt(len(b))
    lstd=np.linalg.svd(l,compute_uv=False)/np.sqrt(len(l))
    result={'body_axis_std': bstd.tolist(), 'lidar_axis_std': lstd.tolist()}
    if min(bstd[-1],lstd[-1]) < min_axis_std:
        result['status']='insufficient_3d_excitation'
        return result
    u,_,vt=np.linalg.svd(l.T@b)
    correction=np.eye(3); correction[2,2]=np.linalg.det(vt.T@u.T)
    rot=vt.T@correction@u.T
    residual=l@rot.T-b
    result.update(status='candidate_only_unverified', rotation_lidar_imu_to_body_imu=rot.tolist(),
                  rms_residual=float(np.sqrt(np.mean(np.sum(residual**2,axis=1)))))
    return result
